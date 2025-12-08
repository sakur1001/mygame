#include "TileMap.h"
#include <fstream>
#include <iostream>
#include <filesystem>

TileMap::TileMap(const std::string& mapPath)
{
    // 1. 计算资源根目录（assets/maps/）
    std::filesystem::path fullPath = std::filesystem::absolute(mapPath);
    std::filesystem::path dir = fullPath.parent_path();
    assetBasePath = dir.string() + "/";

    // 2. 读取 map.tmj
    std::ifstream file(mapPath);
    if (!file.is_open()) {
        std::cerr << "[TileMap] Cannot open map: " << mapPath << std::endl;
        return;
    }

    json mapJson;
    try {
        file >> mapJson;
    }
    catch (const std::exception& e) {
        std::cerr << "[TileMap] JSON parse error: " << e.what() << std::endl;
        return;
    }

    mapTileWidth = mapJson["width"];
    mapTileHeight = mapJson["height"];
    tileSizeX = mapJson["tilewidth"];
    tileSizeY = mapJson["tileheight"];

    // 3. 加载所有 tilesets（支持外部 .tsj）
    for (const auto& ts : mapJson["tilesets"]) {
        uint32_t firstGid = ts["firstgid"];
        std::string tsjPath = assetBasePath + ts["source"].get<std::string>();

        std::ifstream tsFile(tsjPath);
        if (!tsFile.is_open()) {
            std::cerr << "[TileMap] Cannot open tileset: " << tsjPath << std::endl;
            continue;
        }

        json tsJson;
        tsFile >> tsJson;

        std::string imageRel = tsJson["image"];  // 例如 "../tiles/map.png"
        std::string imageAbs = assetBasePath + imageRel;

        // 修复 Windows 路径斜杠
     
            std::replace(imageAbs.begin(), imageAbs.end(), '\\', '/');

        TilesetInfo info;
        info.firstGid = firstGid;
        info.tileWidth = tsJson["tilewidth"];
        info.tileHeight = tsJson["tileheight"];
        info.columns = tsJson["columns"];
        info.margin = tsJson.value("margin", 0);
        info.spacing = tsJson.value("spacing", 0);

        info.texture = std::make_unique<Texture>(imageAbs);
        if (!info.texture->tex) {
            std::cerr << "[TileMap] Failed to load texture: " << imageAbs << std::endl;
        }

        tilesets.push_back(std::move(info));
    }

    // 4. 加载所有 tilelayer 的 data
    for (const auto& layer : mapJson["layers"]) {
        if (layer["type"] != "tilelayer" || !layer.value("visible", true)) continue;

        std::vector<uint32_t> data;
        data.reserve(layer["width"].get<int>() * layer["height"].get<int>());

        for (auto gid : layer["data"]) {
            data.push_back(gid.get<uint32_t>());
        }

        layersData.push_back(std::move(data));
        layersWidth.push_back(layer["width"]);
    }

    std::cout << "[TileMap] Loaded " << mapTileWidth << "x" << mapTileHeight
        << " (" << layersData.size() << " layers)\n";
}

void TileMap::Render(SDL_Renderer* renderer, const SDL_FRect& cameraView)
{
    // 计算可见 tile 范围
    int startX = std::max(0, static_cast<int>(cameraView.x / tileSizeX));
    int endX = std::min(mapTileWidth, static_cast<int>((cameraView.x + cameraView.w) / tileSizeX) + 1);
    int startY = std::max(0, static_cast<int>(cameraView.y / tileSizeY));
    int endY = std::min(mapTileHeight, static_cast<int>((cameraView.y + cameraView.h) / tileSizeY) + 1);

    //遍历所有图层
    for (size_t layerIdx = 0; layerIdx < layersData.size(); ++layerIdx) {
        const auto& data = layersData[layerIdx];
        int layerW = layersWidth[layerIdx];

        for (int ty = startY; ty < endY; ++ty) {
            for (int tx = startX; tx < endX; ++tx) {
                uint32_t gid = data[ty * layerW + tx];
                if (gid == 0) continue;

                // 查找所属 tileset
                const TilesetInfo* tileset = nullptr;
                for (const auto& ts : tilesets) {
                    if (gid >= ts.firstGid) {
                        tileset = &ts;
                    }
                    else {
                        break;
                    }
                }
                if (!tileset || !tileset->texture) continue;

                uint32_t localId = gid - tileset->firstGid;
                int col = localId % tileset->columns;
                int row = localId / tileset->columns;

                SDL_Rect srcRect{
                    tileset->margin + col * (tileset->tileWidth + tileset->spacing),
                    tileset->margin + row * (tileset->tileHeight + tileset->spacing),
                    tileset->tileWidth,
                    tileset->tileHeight
                };

                SDL_FRect dstRect{
                    static_cast<float>(tx * tileSizeX) - cameraView.x, // ← 加 - cameraView.x
                    static_cast<float>(ty * tileSizeY) - cameraView.y,   // ← 加 - cameraView.y
                    static_cast<float>(tileSizeX),
                    static_cast<float>(tileSizeY)
                };

                tileset->texture->Draw(renderer, srcRect, dstRect);
            }
        }
    }
}
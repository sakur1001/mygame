#pragma once


#include "../Graphics/Texture.h"
#include <SDL.h>
#include <vector>
#include <memory>
#include <string>
#include "json.hpp"

using json = nlohmann::json;

class TileMap {
public:
    explicit TileMap(const std::string& mapPath);  // 传入 assets/maps/map3.tmj
    ~TileMap() = default;

    void Render(SDL_Renderer* renderer, const SDL_FRect& cameraView);

    int GetWidth() const { return mapTileWidth; }
    int GetHeight() const { return mapTileHeight; }

private:
    struct TilesetInfo {
        uint32_t firstGid = 0;
        std::unique_ptr<Texture> texture;
        int tileWidth = 0;
        int tileHeight = 0;
        int columns = 0;
        int margin = 0;
        int spacing = 0;
    };

    int mapTileWidth = 0;
    int mapTileHeight = 0;
    int tileSizeX = 64;
    int tileSizeY = 64;

    std::vector<TilesetInfo> tilesets;
    std::vector<std::vector<uint32_t>> layersData;  // 多个层
    std::vector<int> layersWidth;

    std::string assetBasePath;  // map文件所在目录，用于解析相对路径
};
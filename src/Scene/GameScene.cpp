#include "Scene/GameScene.h"
#include "Core/Application.h"
#include "Graphics/Texture.h"
#include "Graphics/Camera2D.h"
#include <cmath>
#include "Scene/TileMap.h"                
GameScene::GameScene()
{
    playerTex = std::make_unique<Texture>("assets/textures/dplayer.png");
   
    tileMap = std::make_unique<TileMap>("assets/maps/map3.tmj");

    camera = std::make_unique<Camera2D>(1280, 720);
}

void GameScene::Update(float dt)
{
    const Uint8* keys = SDL_GetKeyboardState(nullptr);
    float vx = 0.f, vy = 0.f;
    if (keys[SDL_SCANCODE_W]) { vy -= speed; player.dir = UP; }
    if (keys[SDL_SCANCODE_S]) { vy += speed; player.dir = DOWN; }
    if (keys[SDL_SCANCODE_A]) { vx -= speed; player.dir = LEFT; }
    if (keys[SDL_SCANCODE_D]) { vx += speed; player.dir = RIGHT; }

    player.rect.x += vx * dt;
    player.rect.y += vy * dt;

    float mapW = tileMap->GetWidth() * 64;
    float mapH = tileMap->GetHeight() * 64;

    // 限制角色不能跑出地图
    if (player.rect.x < 0)  player.rect.x = 0;
    if (player.rect.y < 0) player.rect.y = 0;
    if (player.rect.x + player.rect.w > mapW)
        player.rect.x = mapW - player.rect.w;
    if (player.rect.y + player.rect.h > mapH)
        player.rect.y = mapH - player.rect.h;

    player.isMoving = (fabsf(vx) > 0.1f || fabsf(vy) > 0.1f);
    static int idleFrame[4] = {
        1,  // DOWN：站立是第1张
        1,  // UP：第1张
        0,  // RIGHT：第0张
        0   // LEFT：第0张
    };
    // 动画：仅移动时循环12帧
    if (player.isMoving) {
        player.animTimer += dt;
        if (player.animTimer >= FRAME_TIME) {
            player.frame = (player.frame + 1) % 3;   // 只循环三帧
            player.animTimer -= FRAME_TIME;
        }
    }
    else {
        player.frame = idleFrame[player.dir];  // 站立
    }

    camera->Follow(player.rect, dt);  // 跟随（假设Camera2D::Follow接受FRect）
}

void GameScene::Render(SDL_Renderer* renderer)
{
    camera->Apply(renderer);
    tileMap->Render(renderer, camera->GetView());

    SDL_FRect playerScreen = { 0 };  // 新建屏幕位置
    const SDL_FRect& view = camera->GetView();
    playerScreen.x = player.rect.x - view.x;     // ← 减！
    playerScreen.y = player.rect.y - view.y;     // ← 减！
    playerScreen.w = player.rect.w;
    playerScreen.h = player.rect.h;

    SDL_Rect src;
    src.x = player.frame * FRAME_W;         // 0、1、2 列
    src.y = player.dir * FRAME_H;         // 4 行（下、左、右、上）
    src.w = FRAME_W;
    src.h = FRAME_H;

    // 绘制：无缩放（原64x64）
    playerTex->Draw(renderer, src, playerScreen);
}
#include "Scene/GameScene.h"
#include "Core/Application.h"
#include <cmath>
GameScene::GameScene()
{
    playerTex = std::make_unique<Texture>("assets/dplayer.png");
    camera = std::make_unique<Camera2D>(3000, 2000);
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
    SDL_Rect src;
    src.x = player.frame * FRAME_W;         // 0、1、2 列
    src.y = player.dir * FRAME_H;         // 4 行（下、左、右、上）
    src.w = FRAME_W;
    src.h = FRAME_H;

    // 绘制：无缩放（原64x64）
    playerTex->Draw(renderer, src, player.rect);
}
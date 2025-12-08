#pragma once
#include "Scene/IScene.h"

#include <memory>
class Texture;
class Camera2D;
class TileMap;



class GameScene : public IScene
{
public:
    GameScene();
    void Update(float dt) override;
    void Render(SDL_Renderer* renderer) override;

private:
    enum Direction {
        DOWN = 0,
        UP = 1,
        RIGHT = 2,
        LEFT = 3
       
      
    };

    std::unique_ptr<Texture> playerTex;    // 角色图片
    //SDL_FRect player{ 200, 200, 64, 64 };  // 角色位置和大小（浮点，移动更丝滑）
    struct Player {
        SDL_FRect rect = { 200.f, 200.f, 64.f, 64.f };  // x,y,w,h=64（原尺寸显示）
        int frame = 0;
        float animTimer = 0.f;
        bool isMoving = false;
        Direction dir = DOWN;    // 当前朝向
    };
    Player player;


    std::unique_ptr<Camera2D> camera;      // 相机
    std::unique_ptr<TileMap> tileMap;
    const int FRAME_W = 64;
    const int FRAME_H = 64;
  
    const float FRAME_TIME = 1.f / 8.f; 


    float speed = 300.0f;                  // 每秒移动 300 像素
};
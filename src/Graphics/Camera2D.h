#pragma once
#include <SDL.h>

class Camera2D
{
public:
    Camera2D(int worldW, int worldH);
    void Follow(const SDL_FRect& target, float dt);  // 每帧调用，让相机跟随角色
    void Apply(SDL_Renderer* renderer) const;    // 在渲染前调用，设置视口
    const SDL_FRect& GetView() const { return view; }

private:
    SDL_FRect view{ 0, 0, 1280, 720 };// 相机当前看到的矩形区域（世界坐标）
    float lerpSpeed = 6.0f;   // 跟随平滑度，越大越跟得紧
}; 

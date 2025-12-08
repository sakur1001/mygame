#include "Graphics/Camera2D.h"
#include <algorithm>     // 用到 std::max 和 std::min

Camera2D::Camera2D(int worldW, int worldH)
{
    view.w = 1280;
    view.h = 720;
}

void Camera2D::Follow(const SDL_FRect& target, float dt)
{

    //理想的相机左上角坐标
    float targetX = target.x + target.w / 2 - view.w / 2;
    float targetY = target.y + target.h / 2 - view.h / 2;
  /*  view.x = target.x + target.w / 2 - view.w / 2;
    view.y = target.y + target.h / 2 - view.h / 2;*/
       // 跟随平滑度，越大越跟得紧
   
    float t = 1 - exp(-lerpSpeed* dt);

    view.x += (targetX - view.x) * t;
    view.y += (targetY - view.y) * t;
    // // 步骤2：用线性插值（lerp）平滑地向目标位置移动
    //view.x += (targetX - view.x) * lerpSpeed * dt;
    //view.y += (targetY - view.y) * lerpSpeed * dt;
    ///*lerpSpeed × dt 这一项决定了每帧移动的百分比：
    //lerpSpeed = 6, dt ≈ 0.016（60FPS）→ 每帧移动约 9.6 %
    //10 帧后就追上 90 % 了，感觉非常跟手又不僵硬*/

    // 步骤3：边界限制，防止相机看到世界外面
    const float mapPixelWidth = 20 * 64;   // 你当前地图 20格 × 64px
    const float mapPixelHeight = 20 * 64;

    view.x = std::max(0.0f, std::min(view.x, mapPixelWidth - view.w));
    view.y = std::max(0.0f, std::min(view.y, mapPixelHeight - view.h));
}  

void Camera2D::Apply(SDL_Renderer* renderer) const
{
    //SDL_Rect viewport = { (int)view.x, (int)view.y, (int)view.w, (int)view.h };
    ////调用这行后，SDL 就会把世界坐标 (view.x, view.y 对准窗口左上角
    //SDL_RenderSetViewport(renderer, &viewport);
}
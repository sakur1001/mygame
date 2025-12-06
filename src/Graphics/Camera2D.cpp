#include "Graphics/Camera2D.h"
#include <algorithm>

Camera2D::Camera2D(int worldW, int worldH)
{
    view.w = 1280;
    view.h = 720;
}

void Camera2D::Follow(const SDL_FRect& target, float dt)
{
    float targetX = target.x + target.w / 2 - view.w / 2;
    float targetY = target.y + target.h / 2 - view.h / 2;

    view.x += (targetX - view.x) * lerpSpeed * dt;
    view.y += (targetY - view.y) * lerpSpeed * dt;

    view.x = std::max(0.0f, std::min(view.x, 3000.0f - view.w));
    view.y = std::max(0.0f, std::min(view.y, 2000.0f - view.h));
}  

void Camera2D::Apply(SDL_Renderer* renderer) const
{
    SDL_Rect viewport = { (int)view.x, (int)view.y, (int)view.w, (int)view.h };
    SDL_RenderSetViewport(renderer, &viewport);
}
#pragma once
#include <SDL.h>

class Camera2D
{
public:
    Camera2D(int worldW, int worldH);
    void Follow(const SDL_FRect& target, float dt);
    void Apply(SDL_Renderer* renderer) const;

private:
    SDL_FRect view{ 0, 0, 1280, 720 };
    float lerpSpeed = 6.0f;
};

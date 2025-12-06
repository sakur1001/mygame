#pragma once

#include <SDL.h>

class IScene
{
public:
    virtual ~IScene() = default;
    virtual void Update(float dt) = 0;
    virtual void Render(SDL_Renderer* renderer) = 0;
};
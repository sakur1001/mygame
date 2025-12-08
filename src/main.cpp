#define SDL_MAIN_HANDLED
#include "Core/Application.h"
#include "Scene/GameScene.h"

int main(int, char**)
{
  

    Application app("My 2D Engine - WASD + Camera", 1280, 720);
    app.Run(std::make_unique<GameScene>());
    return 0;
}
#pragma once
#include <SDL.h>
#include <memory>
#include <string>

class IScene;

class Application
{
public:
    Application(const std::string& title, int w, int h);
    ~Application();

    void Run(std::unique_ptr<IScene> initialScene);

    static Application& Instance() { return *s_Instance; }
    SDL_Renderer* GetRenderer() const { return renderer; }
    float GetDeltaTime() const { return deltaTime; }

private:
    void PollEvents();
    void Update();
    void Render();

    static Application* s_Instance;

    SDL_Window* window = nullptr;  //窗口
    SDL_Renderer* renderer = nullptr; //渲染器
    bool running = true;   //控制主循环
    float deltaTime = 0.0f;   //当前帧与上一帧的时间差（秒）
    Uint64 lastTick = 0;      //上一帧的性能计数器值，用于计算 dt

    std::unique_ptr<IScene> currentScene;
};
#include "Core/Application.h"
#include "Scene/IScene.h"
#include <SDL_image.h>
#include <stdexcept>

Application* Application::s_Instance = nullptr;

Application::Application(const std::string& title, int w, int h)
{
    s_Instance = this; // 把自己赋值给单例指针

    if (SDL_Init(SDL_INIT_VIDEO) != 0)            //初始化 SDL 视频子系统，失败就抛异常
        throw std::runtime_error(SDL_GetError());

    IMG_Init(IMG_INIT_PNG);         //初始化 SDL_image，支持 PNG 格式

    window = SDL_CreateWindow(title.c_str(),
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, SDL_WINDOW_RESIZABLE | SDL_WINDOW_INPUT_FOCUS);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    //创建硬件加速 + 垂直同步的渲染器（锁帧 60 FPS，防撕裂）

    SDL_RenderSetLogicalSize(renderer, 1280, 720);
    lastTick = SDL_GetPerformanceCounter();   //记录构造时刻的性能计数器，作为第一帧的起点
    SDL_StopTextInput();
}

Application::~Application()
{
    //先创建的后销毁
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit(); 
}

void Application::Run(std::unique_ptr<IScene> initialScene)
{
    currentScene = std::move(initialScene);
    //把外部传进来的场景所有权转移到 Application 内部
    while (running)
    {
        Uint64 now = SDL_GetPerformanceCounter();
        deltaTime = (now - lastTick) / (float)SDL_GetPerformanceFrequency();
        lastTick = now;

        PollEvents();
        Update();
        Render();
    }
}

void Application::PollEvents()
{
    SDL_Event e;
    //这个 while 循环平均耗时 < 0.1 毫秒，根本感觉不到。
    while (SDL_PollEvent(&e))    //取出事件
    {
        if (e.type == SDL_QUIT) running = false;  //窗口关闭事件
    } 
}

void Application::Update()
{
    if (currentScene) currentScene->Update(deltaTime);
}

void Application::Render()
{
    SDL_SetRenderDrawColor(renderer, 30, 30, 50, 255);
    SDL_RenderClear(renderer);

    if (currentScene) currentScene->Render(renderer);

    SDL_RenderPresent(renderer);
}
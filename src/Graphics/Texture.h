#pragma once
#include <SDL.h>
#include <string>

class Texture
{
public:
    explicit Texture(const std::string& path);
    ~Texture();

   /* void Draw(SDL_Renderer* renderer, SDL_FRect dst);
    void Draw(SDL_Renderer* renderer, SDL_Rect dst);*/
    void Draw(SDL_Renderer* renderer, const SDL_Rect& src, SDL_FRect dst);
    void Draw(SDL_Renderer* renderer, const SDL_Rect& src, SDL_Rect dst);


    SDL_Texture* tex = nullptr;
private:
   
    int w = 0, h = 0;
};
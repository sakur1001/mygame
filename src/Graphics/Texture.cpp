#include "Graphics/Texture.h"
#include "Core/Application.h"
#include <SDL_image.h>
#include <iostream>

Texture::Texture(const std::string& path)
{
    SDL_Surface* surf = IMG_Load(path.c_str());
    if (!surf) {
        std::cerr << "IMG_Load failed: " << path << " - " << IMG_GetError() << std::endl;
        return;
    }
    tex = SDL_CreateTextureFromSurface(Application::Instance().GetRenderer(), surf);
    w = surf->w; h = surf->h;
    SDL_FreeSurface(surf);
}

Texture::~Texture()
{
    if (tex) SDL_DestroyTexture(tex);
}

//void Texture::Draw(SDL_Renderer* renderer, SDL_FRect dst)
//{
//    if (tex) SDL_RenderCopyF(renderer, tex, nullptr, &dst);
//}
//
//void Texture::Draw(SDL_Renderer* renderer, SDL_Rect dst)
//{
//    if (tex) SDL_RenderCopy(renderer, tex, nullptr, &dst);
//}

void Texture::Draw(SDL_Renderer* renderer, const SDL_Rect& src, SDL_FRect dst)
{
    if (tex) SDL_RenderCopyF(renderer, tex, &src, &dst);
}

void Texture::Draw(SDL_Renderer* renderer, const SDL_Rect& src, SDL_Rect dst)
{
    if (tex) SDL_RenderCopy(renderer, tex, &src, &dst);
}

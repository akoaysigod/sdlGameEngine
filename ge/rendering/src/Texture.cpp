#include "../include/ge/Texture.h"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "../include/ge/Font.h"
#include "../include/ge/Renderer.h"

#include <iostream>

using namespace ge;

namespace {
// Turns a freshly loaded/rendered surface into a Texture, taking ownership of
// the surface. Returns nullptr, after printing why, if either step failed.
std::shared_ptr<Texture> fromSurface(SDL_Surface *rawSurface,
                                     const std::string &source,
                                     const std::shared_ptr<Renderer> &renderer) {
  if (!rawSurface) {
    std::cerr << "ge::Texture: could not load " << source << ": "
              << SDL_GetError() << std::endl;
    return nullptr;
  }
  std::unique_ptr<SDL_Surface, void(*)(SDL_Surface *)> surface(rawSurface, SDL_DestroySurface);

  SDL_Texture *rawTexture = SDL_CreateTextureFromSurface(renderer->getCPtr(), surface.get());
  if (!rawTexture) {
    std::cerr << "ge::Texture: could not create a texture from " << source << ": "
              << SDL_GetError() << std::endl;
    return nullptr;
  }
  auto texture = std::shared_ptr<SDL_Texture>(rawTexture, SDL_DestroyTexture);
  // SDL3 defaults textures to linear filtering; SDL2 defaulted to nearest.
  SDL_SetTextureScaleMode(texture.get(), SDL_SCALEMODE_NEAREST);

  auto width = surface->w;
  auto height = surface->h;
  SDL_Rect clipRect = {0, 0, width, height};
  return std::make_shared<Texture>(texture, clipRect, width, height);
}
}

Texture::Texture(std::shared_ptr<SDL_Texture> texture,
                 const SDL_Rect &clipRect,
                 const int width,
                 const int height):
  texture(texture), clipRect(clipRect), width(width), height(height) {}

std::shared_ptr<Texture> Texture::init(const std::string &fileName,
                                       const std::shared_ptr<Renderer> &renderer) {
  return fromSurface(IMG_Load(fileName.c_str()), fileName, renderer);
}

std::shared_ptr<Texture> Texture::initFont(const std::shared_ptr<Font> font,
                                           const std::string &str,
                                           const Uint8 &r,
                                           const Uint8 &g,
                                           const Uint8 &b,
                                           const std::shared_ptr<Renderer> &renderer) {
  SDL_Color color = {r, g, b, 255};
  return fromSurface(TTF_RenderText_Solid(font->getCPtr(), str.c_str(), 0, color),
                     "text \"" + str + "\"", renderer);
}

Texture Texture::make(const SDL_Rect &clipRect) {
  return Texture(texture, clipRect, clipRect.w, clipRect.h);
}

SDL_Texture* Texture::getCPtr() const {
  return texture.get();
}

SDL_Rect Texture::getBounds(int x, int y) const {
  return {x, y, width, height};
}

SDL_Rect Texture::getClipRect() const {
  return clipRect;
}

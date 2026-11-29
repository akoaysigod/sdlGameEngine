#include "../include/ge/Renderer.h"

#include "../include/ge/Window.h"

using ge::Renderer;

Renderer::Renderer(const ge::Window &window, int red, int green, int blue):
  r(red), g(green), b(blue),
  sdlRenderer(SDL_CreateRenderer(window.getCPtr(), nullptr), SDL_DestroyRenderer) {
  SDL_SetRenderVSync(sdlRenderer.get(), 1);
}

SDL_Renderer* Renderer::getCPtr() const {
  return sdlRenderer.get();
}

void Renderer::clear() {
  SDL_RenderClear(getCPtr());
}

void Renderer::renderCopy(SDL_Texture *texture,
                          const SDL_Rect &clipRect,
                          const SDL_Rect &rect) const {
  SDL_FRect src = {(float)clipRect.x, (float)clipRect.y, (float)clipRect.w, (float)clipRect.h};
  SDL_FRect dst = {(float)rect.x, (float)rect.y, (float)rect.w, (float)rect.h};
  SDL_RenderTexture(getCPtr(), texture, &src, &dst);
}
void Renderer::renderCopyEx(SDL_Texture *texture,
                            const SDL_Rect &clipRect,
                            const SDL_Rect &rect,
                            const double angle) const {
  SDL_FRect src = {(float)clipRect.x, (float)clipRect.y, (float)clipRect.w, (float)clipRect.h};
  SDL_FRect dst = {(float)rect.x, (float)rect.y, (float)rect.w, (float)rect.h};
  SDL_RenderTextureRotated(getCPtr(), texture, &src, &dst, angle, nullptr, SDL_FLIP_NONE);
}
void Renderer::renderRect(const SDL_Rect &rect,
                          const int &r,
                          const int &g,
                          const int &b,
                          const int &a) const {
  SDL_SetRenderDrawColor(getCPtr(), r, g, b, a);
  SDL_FRect frect = {(float)rect.x, (float)rect.y, (float)rect.w, (float)rect.h};
  SDL_RenderFillRect(getCPtr(), &frect);
  //technically don't need to set this back if we weren't using an alpha background.
  SDL_SetRenderDrawColor(getCPtr(), this->r, this->g, this->b, 255);
}
void Renderer::present() {
  SDL_RenderPresent(getCPtr());
}

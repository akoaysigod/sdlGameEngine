#pragma once

#include <SDL3/SDL.h>

#include <memory>
#include <string>

namespace ge {
  class Font;
  class Renderer;

  class Texture {
  public:
    Texture(std::shared_ptr<SDL_Texture> texture,
            const SDL_Rect &clipRect,
            const int width,
            const int height);

    // init and initFont return nullptr if the image can't be loaded or the text
    // can't be rendered (the reason is printed to stderr); check before using.
    static std::shared_ptr<Texture> init(const std::string &fileName,
                                         const std::shared_ptr<Renderer> &renderer);

    static std::shared_ptr<Texture> initFont(const std::shared_ptr<Font> font,
                                             const std::string &str,
                                             const Uint8 &r,
                                             const Uint8 &g,
                                             const Uint8 &b,
                                             const std::shared_ptr<Renderer> &renderer);
    Texture make(const SDL_Rect &clipRect);
    SDL_Texture* getCPtr() const;
    SDL_Rect getBounds(int x, int y) const;
    SDL_Rect getClipRect() const;

    const int width;
    const int height;

  private:
    std::shared_ptr<SDL_Texture> texture;
    const SDL_Rect clipRect;
  };
}

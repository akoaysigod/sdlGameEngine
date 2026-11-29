#pragma once

#include <SDL3/SDL.h>

#include <memory>
#include <iostream>

namespace ge {
  class Rect {
  public:
    static bool collision(const SDL_Rect &one, const SDL_Rect &two) {
      SDL_Rect result;
      return SDL_GetRectIntersection(&one, &two, &result);
    }
  };
}

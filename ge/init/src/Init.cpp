#include "../include/ge/Init.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <iostream>

using namespace ge;

bool Init::SDL() {
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
    std::cout << SDL_GetError() << std::endl;
    SDL_Quit();
    return false;
  }

  return true;
}

bool Init::SDLAudio() {
  if (!MIX_Init()) {
    std::cout << SDL_GetError() << std::endl;
    return false;
  }
  return true;
}

bool Init::SDLTTF() {
  if (!TTF_Init()) {
    return false;
  }
  return true;
}

void Init::quitSDL() {
  SDL_Quit();
}

void Init::quitSDLAudio() {
  MIX_Quit();
}

void Init::quitTTF() {
  TTF_Quit();
}

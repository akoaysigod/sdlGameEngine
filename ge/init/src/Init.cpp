#include "../include/ge/Init.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#ifdef GE_USE_MIXER
#include <SDL3_mixer/SDL_mixer.h>
#endif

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

#ifdef GE_USE_MIXER
bool Init::SDLAudio() {
  if (Mix_OpenAudio(0, NULL) < 0) {
    std::cout << Mix_GetError() << std::endl;
    return false;
  }
  return true;
}
#endif

bool Init::SDLTTF() {
  if (!TTF_Init()) {
    return false;
  }
  return true;
}

void Init::quitSDL() {
  SDL_Quit();
}

#ifdef GE_USE_MIXER
void Init::quitSDLAudio() {
  Mix_Quit();
}
#endif

void Init::quitTTF() {
  TTF_Quit();
}

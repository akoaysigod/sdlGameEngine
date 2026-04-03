#include "../include/ge/Window.h"

using ge::Window;

namespace {
// SDL3's SDL_CreateWindow no longer takes a position, so set it at creation
// through properties (avoids the window appearing centered and then jumping).
// SDL_WINDOWPOS_CENTERED / SDL_WINDOWPOS_UNDEFINED still work as positions.
SDL_Window* createWindow(const std::string &name, int x, int y, int width, int height) {
  SDL_PropertiesID props = SDL_CreateProperties();
  SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, name.c_str());
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, x);
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, y);
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, width);
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, height);
  SDL_Window *window = SDL_CreateWindowWithProperties(props);
  SDL_DestroyProperties(props);
  return window;
}
}

Window::Window(const std::string &name, int positionX, int positionY, int width, int height):
  sdlWindow(createWindow(name, positionX, positionY, width, height), SDL_DestroyWindow) {
}

SDL_Window* Window::getCPtr() const {
  return sdlWindow.get();
}

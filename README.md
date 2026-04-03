# Dependencies
SDL3 (tested with 3.4)
SDL3_image (tested with 3.4)
SDL3_ttf (tested with 3.2)
SDL3_mixer, optional and currently disabled, see below

Dependencies are located with `find_package`, so anything that installs the SDL3 CMake
config files works (Homebrew, distro packages, vcpkg, or building SDL yourself and
pointing `CMAKE_PREFIX_PATH` at it).
- macOS: `brew install sdl3 sdl3_image sdl3_ttf`
- Linux: also requires libuuid (`uuid-dev` on Debian/Ubuntu)

CMake, at least 3.16

Audio: the `sound` module still uses the old SDL2_mixer API, which SDL3_mixer 3.x removed,
so it is excluded from the build. `-DUSE_SDL_MIXER=ON` will not compile until it is
ported to the new `MIX_*` API.

C++17, although I think this can be downgraded as I removed all the features
being used, I may add some back in the future though.

Originally tested using clang 5.0 and Visual Studio 17. The SDL3 port has been built
with Apple clang 21.

# build
```sh
mkdir build
cd build
cmake ..
# if you need to install clang manually I used the following flags for Linux,
# -DCMAKE_CXX_FLAGS=-I/pathTo/clang/include/c++/v1
# -DCMAKE_EXE_LINKER_FLAGS='-L/pathTo/clang/lib -lc++ -lc++experimental'
# for macOS,
# -DCMAKE_CXX_COMPILER=/pathTo/llvm/bin/clang++
make
```

On Windows, Open -> CMake..., hopefully it builds. I try to keep it up to date but
I don't generally develop on Windows machines.

# basic example usage
```c++
#include <SDL3/SDL.h>
#include <ge/GameTimer.h>
#include <ge/Init.h>
#include <ge/Renderer.h>
#include <ge/Scene.h>
#include <ge/SpriteNode.h>
#include <ge/Texture.h>
#include <ge/Window.h>

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;

void run() {
  // window position (100, 100), SDL_WINDOWPOS_CENTERED also works
  auto window = ge::Window("window", 100, 100, SCREEN_WIDTH, SCREEN_HEIGHT);
  // RGB color, will render a black window
  auto renderer = std::make_shared<ge::Renderer>(window, 0, 0, 0);
  auto scene = std::make_shared<ge::Scene>(SCREEN_WIDTH, SCREEN_HEIGHT);
  auto texture = ge::Texture::init("./pathToTextures", renderer);
  auto sprite = std::make_shared<ge::SpriteNode>(texture);
  scene->add(sprite);

  auto gameTimer = ge::GameTimer();
  auto shouldQuit = false;
  while (!shouldQuit) {
    gameTimer.startCap();
    SDL_PumpEvents();
    double delta = gameTimer.update();
    const bool *keyState = SDL_GetKeyboardState(nullptr);
    if (keyState[SDL_SCANCODE_ESCAPE]) {
      shouldQuit = true;
    }

    renderer->clear();

    scene->update(delta);
    scene->render(renderer);

    renderer->present();

    gameTimer.capFrameRate();
  }
}

int main() {
  if (!ge::Init::SDL()) {
    ge::Init::quitSDL();
    return 1;
  }

  if (!ge::Init::SDLTTF()) {
    ge::Init::quitTTF();
    return 1;
  }

  run();

  ge::Init::quitTTF();
  ge::Init::quitSDL();

  return 0;
}

```

So much boilerplate :(. I will abstract some of this stuff someday.

# Todo
Wrap SDL IO.
Port the sound module to the SDL3_mixer 3.x API.
Figure out how to compile with CMake on Windows without opening VS.

# Useful snippets
Not directly related to the use of this engine but things I had to do while using it in
a game to get everything to work nicely.

Mostly here so I don't forget these things.

To get Windows to work,
```c++
#ifdef WIN32
#include <Windows.h>
#endif

int main() {}

#ifdef WIN32
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                      _In_opt_ HINSTANCE hPrevInstance,
                      _In_ LPWSTR    lpCmdLine,
                      _In_ int       nCmdShow) {
  return main();
}
#endif
```

To fix apple directories
```c++
#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

// https://stackoverflow.com/questions/516200/relative-paths-not-working-in-xcode-c}
#ifdef __APPLE__
void setMacDir() {
  CFBundleRef mainBundle = CFBundleGetMainBundle();
  CFURLRef resourcesURL = CFBundleCopyResourcesDirectoryURL(mainBundle);
  char path[PATH_MAX];
  if (!CFURLGetFileSystemRepresentation(resourcesURL, TRUE, (UInt8 *)path, PATH_MAX)) {
  // error!
  }
  CFRelease(resourcesURL);

  chdir(path);
  std::cout << "Current Path: " << path << std::endl;
}
#endif

int main() {
  #if __APPLE__
    setMacDir();
  #endif
}
```

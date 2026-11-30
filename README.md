# Dependencies
SDL3 (tested with 3.4)
SDL3_image (tested with 3.4)
SDL3_ttf (tested with 3.2)
SDL3_mixer (tested with 3.2)

Dependencies are located with `find_package`, so anything that installs the SDL3 CMake
config files works (Homebrew, distro packages, vcpkg, or building SDL yourself and
pointing `CMAKE_PREFIX_PATH` at it).
- macOS: `brew install sdl3 sdl3_image sdl3_ttf sdl3_mixer`
- Linux: also requires libuuid (`uuid-dev` on Debian/Ubuntu)

CMake, at least 3.16

C++20 (designated initializers are used for audio play options).

Originally tested using clang 5.0 and Visual Studio 17. The SDL3 port has been built
with Apple clang 21 and GCC 15.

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

# audio
Call `ge::Init::SDLAudio()` after `ge::Init::SDL()` to start SDL3_mixer.

Like `Renderer` for textures, a `Mixer` is created once and passed to everything that plays
sound. Volumes are gains: `1.0` is unchanged, `0.0` is silent, above `1.0` is louder. Times
are milliseconds.

- `MusicPlayer` streams a song and loops it. Music is exclusive: starting one stops any other,
  fading it out over the new song's `fadeInMs`, which gives a crossfade.
- `SfxPlayer` decodes a short sound up front, and repeated plays overlap (8 voices by default).
- `Track` is what both are built on. Use it for anything else: layered music, ambience,
  seeking, speed/pitch, panning, 3D position, a callback when playback stops.
- `Audio` is loaded sound data, which can be shared between tracks.
- Volume is layered: a track's own volume (e.g. per sound effect) times its tags' volumes
  (`Mixer::setTagVolume`, for music/effects sliders) times the mixer's master volume.
- Every class has `getCPtr()` for SDL3_mixer features that aren't wrapped.

```c++
#include <ge/Audio.h>
#include <ge/Init.h>
#include <ge/Mixer.h>
#include <ge/MusicPlayer.h>
#include <ge/SfxPlayer.h>
#include <ge/Track.h>

void runWithSound() {
  // opens the default playback device
  auto mixer = std::make_shared<ge::Mixer>();

  ge::MusicPlayer title(mixer, "./title.ogg");
  ge::MusicPlayer level(mixer, "./level.ogg");
  title.play();                                  // loops forever by default
  level.play({.loops = -1, .fadeInMs = 1000});   // crossfades from title over 1s

  ge::SfxPlayer jump(mixer, "./jump.wav");
  ge::SfxPlayer explosion(mixer, "./explosion.wav");
  explosion.setVolume(1.5f);                     // louder than other effects
  jump.play()->setPan(-0.5f);                    // this copy plays slightly left
  jump.play({.fadeInMs = 50})->setSpeed(1.2f);   // this one higher and faster

  // a rain loop under the music, positioned to the right
  ge::Track rain(mixer, ge::Audio::init(mixer, "./rain.ogg", ge::Audio::Load::Stream));
  rain.setVolume(0.3f);
  rain.setPan(0.8f);
  rain.play({.loops = -1});

  // volume sliders: scale every track with the tag, keeping each one's own volume,
  // so the explosion stays louder than the jump
  mixer->setTagVolume(ge::Mixer::MUSIC_TAG, 0.6f);
  mixer->setTagVolume(ge::Mixer::SFX_TAG, 0.8f);

  // pause effects (not music) behind a menu, slow motion for everything
  mixer->pauseTag(ge::Mixer::SFX_TAG);
  mixer->resumeTag(ge::Mixer::SFX_TAG);
  mixer->setSpeed(0.5f);
  // ... game loop ...
  mixer->stopAll(500);
}

int main() {
  ge::Init::SDL();
  ge::Init::SDLAudio();

  runWithSound();

  // every Mixer, Audio, Track and player must be destroyed before this
  ge::Init::quitSDLAudio();
  ge::Init::quitSDL();
}
```

# Todo
Wrap SDL IO.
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

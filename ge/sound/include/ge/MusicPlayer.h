#pragma once

#include <SDL3_mixer/SDL_mixer.h>

#include <memory>
#include <string>

namespace ge {
  class MusicPlayer {
  public:
    MusicPlayer(const std::string &name);
    void play();
    void pause();
    void stop();
    void setVolume(int volume);

  private:
    //this can priobab
    std::shared_ptr<Mix_Music> track;
  };
}

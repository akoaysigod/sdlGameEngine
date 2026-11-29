#pragma once

#include "PlayOptions.h"
#include "Track.h"

#include <memory>
#include <string>

namespace ge {
  class Audio;
  class Mixer;

  // Background music, streamed from disk and looping forever by default.
  //
  // Music is exclusive: starting a MusicPlayer stops any other track tagged
  // Mixer::MUSIC_TAG on the same mixer, so switching scenes never leaves two songs
  // playing. The old music fades out over the new one's fadeInMs, so
  //   next.play({.loops = -1, .fadeInMs = 1000});
  // crossfades. For layered music (stems, ambience) use plain Tracks instead.
  class MusicPlayer {
  public:
    MusicPlayer(std::shared_ptr<Mixer> mixer, const std::string &path);
    MusicPlayer(std::shared_ptr<Mixer> mixer, std::shared_ptr<Audio> audio);

    // Resumes if paused. Otherwise starts, stopping other music; does nothing if
    // already playing (track().play() restarts it).
    void play(const PlayOptions &options = {.loops = -1});
    void pause();
    void resume();
    void stop(Sint64 fadeOutMs = 0);

    // 1.0 is unchanged, 0.0 is silent, above 1.0 boosts. Negative values clamp to 0.
    void setVolume(float gain);
    float getVolume() const;

    bool isPlaying() const;
    bool isPaused() const;

    // Everything else: seeking, speed, panning, stopped callback, ...
    Track& track();
    const Track& track() const;

  private:
    std::shared_ptr<Mixer> mixer;
    Track music;

    void stopOtherMusic(Sint64 fadeOutMs);
  };
}

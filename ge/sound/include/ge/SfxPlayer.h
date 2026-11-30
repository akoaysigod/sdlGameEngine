#pragma once

#include "PlayOptions.h"
#include "Track.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace ge {
  class Audio;
  class Mixer;

  // A sound effect, decoded up front. Each play() overlaps any copies already
  // playing, up to maxVoices at once; beyond that the oldest copy is restarted.
  // Voices are tagged Mixer::SFX_TAG, so Mixer's tag functions act on all effects.
  class SfxPlayer {
  public:
    SfxPlayer(std::shared_ptr<Mixer> mixer, const std::string &path, std::size_t maxVoices = 8);
    SfxPlayer(std::shared_ptr<Mixer> mixer, std::shared_ptr<Audio> audio, std::size_t maxVoices = 8);

    // Returns the voice now playing, or nullptr if nothing could play. Adjust it to
    // vary this one copy, e.g. play()->setPan(-0.5f). A voice starts each play with
    // this player's volume, normal speed and no panning. The pointer stays valid as
    // long as the SfxPlayer, but a later play() may reuse the voice.
    Track* play(const PlayOptions &options = {});

    // Stops every copy of this effect.
    void stop(Sint64 fadeOutMs = 0);

    // How loud this effect is relative to others; the Mixer::SFX_TAG volume scales
    // all effects on top of it. Applies to copies already playing and future ones.
    // 1.0 is unchanged, 0.0 is silent, above 1.0 boosts. Negative values clamp to 0.
    void setVolume(float gain);
    float getVolume() const;

    std::size_t getMaxVoices() const;
    // Voices created so far (they are kept and reused); never more than getMaxVoices().
    std::size_t getVoiceCount() const;

  private:
    std::shared_ptr<Mixer> mixer;
    std::shared_ptr<Audio> sfx;
    std::size_t maxVoices;
    std::vector<std::unique_ptr<Track>> voices;
    std::size_t nextVoice = 0;
    float gain = 1.0f;

    Track* acquireVoice();
  };
}

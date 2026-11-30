#pragma once

#include "PlayOptions.h"

#include <SDL3_mixer/SDL_mixer.h>

#include <memory>
#include <string>
#include <unordered_map>

namespace ge {
  class Audio;

  // Owns an SDL3_mixer mixer attached to the default playback device.
  //
  // Requires ge::Init::SDLAudio() first. Tracks and players hold a shared_ptr to
  // their Mixer so it outlives them (destroying a MIX_Mixer destroys its tracks).
  // Every Mixer, Audio, Track and player must be destroyed before
  // ge::Init::quitSDLAudio(), which frees all SDL3_mixer objects.
  class Mixer {
  public:
    // Tags MusicPlayer and SfxPlayer put on their tracks, for the tag functions below,
    // e.g. mixer->setTagVolume(ge::Mixer::SFX_TAG, 0.5f).
    static constexpr const char *MUSIC_TAG = "ge.music";
    static constexpr const char *SFX_TAG = "ge.sfx";

    Mixer();

    MIX_Mixer* getCPtr() const;

    // Master gain applied to everything this mixer plays.
    // 1.0 is unchanged, 0.0 is silent, above 1.0 boosts. Negative values clamp to 0.
    void setVolume(float gain);
    float getVolume() const;

    // Master playback rate for every track, on top of each track's own speed; changes
    // speed and pitch together (slow motion, fast forward). Clamped to 0.01 to 100.
    void setSpeed(float ratio);
    float getSpeed() const;

    void stopAll(Sint64 fadeOutMs = 0);
    void pauseAll();
    void resumeAll();

    // Fire and forget: plays the audio once on an internal track. It can't be stopped
    // early (except by stopAll) or adjusted; use a Track for that.
    void playOnce(const std::shared_ptr<Audio> &audio);

    // Act on every track with the tag (see Track::tag), all at the same instant.
    void playTag(const std::string &tag, const PlayOptions &options = {});
    void stopTag(const std::string &tag, Sint64 fadeOutMs = 0);
    void pauseTag(const std::string &tag);
    void resumeTag(const std::string &tag);

    // A volume slider for a group of tracks, such as all music or all sound effects.
    // It multiplies each tagged track's own volume rather than replacing it, so
    // effects keep their relative loudness, and it also applies to tracks tagged
    // later. A track with several tags gets the product of their volumes.
    // Defaults to 1.0. Negative values clamp to 0.
    //   mixer->setTagVolume(ge::Mixer::MUSIC_TAG, 0.6f);
    // Only affects tracks made through ge::Track (including MusicPlayer and
    // SfxPlayer), not ones created with MIX_CreateTrack directly.
    void setTagVolume(const std::string &tag, float gain);
    float getTagVolume(const std::string &tag) const;

  private:
    std::unique_ptr<MIX_Mixer, void(*)(MIX_Mixer *)> mixer;
    std::unordered_map<std::string, float> tagVolumes;
  };
}

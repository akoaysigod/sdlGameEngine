#pragma once

#include "PlayOptions.h"

#include <SDL3_mixer/SDL_mixer.h>

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace ge {
  class Audio;
  class Mixer;

  // One playing voice on a Mixer: plays an Audio with its own volume, speed,
  // position and panning. MusicPlayer and SfxPlayer are presets built on this;
  // use Track directly when you need control they don't give.
  //
  // Not copyable or movable (the stopped callback refers to this object); hold it
  // by value in its owner or through a smart pointer.
  //
  // Rarer SDL3_mixer features (raw/cooked mix callbacks, groups, audio streams,
  // channel maps) aren't wrapped; use getCPtr() with the MIX_* functions for those.
  class Track {
  public:
    explicit Track(std::shared_ptr<Mixer> mixer, std::shared_ptr<Audio> audio = nullptr);
    ~Track();

    Track(const Track &) = delete;
    Track& operator=(const Track &) = delete;

    // A playing track carries on with the new audio (call play() again if loop
    // points no longer fit). nullptr removes the audio and stops the track.
    void setAudio(std::shared_ptr<Audio> audio);
    std::shared_ptr<Audio> getAudio() const;

    // Starts from the beginning (or options.startMs), restarting if already playing.
    void play(const PlayOptions &options = {});
    // Fades to silence over fadeOutMs before stopping; 0 stops immediately.
    void stop(Sint64 fadeOutMs = 0);
    void pause();
    void resume();

    // True while playing or fading out, false when paused or stopped.
    bool isPlaying() const;
    bool isPaused() const;

    // This track's own volume. What you hear is this times the volume of each of its
    // tags (Mixer::setTagVolume) times the mixer's volume.
    // 1.0 is unchanged, 0.0 is silent, above 1.0 boosts. Negative values clamp to 0.
    void setVolume(float gain);
    float getVolume() const;

    // Remaining repeats of the current play: 0 to finish after this pass, -1 forever.
    // Only affects a track that is playing; play() takes PlayOptions::loops instead.
    void setLoops(int loops);
    int getLoops() const;

    // Seeks a playing track. Has no effect on some streamed formats.
    void setPositionMs(Sint64 ms);
    Sint64 getPositionMs() const;
    // Until the end of the audio, ignoring loops and fades. -1 if unknown, 0 if stopped.
    Sint64 getRemainingMs() const;
    // Time left in the current fade: positive while fading in, negative while
    // fading out, 0 when not fading.
    Sint64 getFadeRemainingMs() const;

    // Playback rate; changes speed and pitch together. 1.0 is normal, 2.0 is twice
    // as fast and an octave higher. Clamped to 0.01 to 100.
    void setSpeed(float ratio);
    float getSpeed() const;

    // Positioning. Each call replaces the previous mode; clearSpatial() returns the
    // track to normal (unpositioned) output.
    //
    // -1.0 is fully left, 0.0 centred, 1.0 fully right.
    void setPan(float pan);
    // Forces stereo output with a gain per side (1.0 unchanged, 0.0 silent).
    void setStereo(float left, float right);
    // Listener is at the origin. x is right, y is up, z is back (negative z is in
    // front). Sound gets quieter with distance.
    void set3DPosition(float x, float y, float z);
    MIX_Point3D get3DPosition() const;
    void clearSpatial();

    // Tags group tracks so Mixer can play, stop, pause or set volume on all tracks
    // with a tag at once. See Mixer::MUSIC_TAG and Mixer::SFX_TAG. Tagging or
    // untagging picks up or drops that tag's volume straight away.
    void tag(const std::string &name);
    void untag(const std::string &name);
    std::vector<std::string> getTags() const;

    // Called when the track stops, because it finished or stop() was called;
    // not on pause or destruction. Pass nullptr to remove it.
    // Runs on the audio thread: keep it short and don't touch game state that
    // isn't thread safe. Calling this Track's methods from it is fine.
    void setOnStopped(std::function<void()> callback);

    MIX_Track* getCPtr() const;

  private:
    friend class Mixer;

    // Declaration order matters: the track must be destroyed before the mixer.
    std::shared_ptr<Mixer> mixer;
    std::shared_ptr<Audio> audio;
    std::function<void()> onStopped;
    float volume = 1.0f;
    std::unique_ptr<MIX_Track, void(*)(MIX_Track *)> track;

    // Pushes volume times the tag volumes to SDL.
    void applyVolume();
    // The Track wrapping a MIX_Track, or nullptr if it wasn't made by ge::Track.
    static Track* fromCPtr(MIX_Track *track);

    Sint64 toFrames(Sint64 ms) const;
    Sint64 toMs(Sint64 frames) const;
    static void SDLCALL stoppedTrampoline(void *userdata, MIX_Track *track);
  };
}

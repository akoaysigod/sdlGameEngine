#include "../include/ge/Mixer.h"

#include "../include/ge/Audio.h"
#include "../include/ge/Track.h"
#include "PlayOptionsProps.h"

#include <algorithm>
#include <iostream>

using ge::Mixer;

Mixer::Mixer():
  mixer(MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr), MIX_DestroyMixer) {
  if (!mixer) {
    std::cout << "Failed to create mixer: " << SDL_GetError() << std::endl;
  }
}

MIX_Mixer* Mixer::getCPtr() const {
  return mixer.get();
}

void Mixer::setVolume(float gain) {
  MIX_SetMixerGain(getCPtr(), std::max(gain, 0.0f));
}

float Mixer::getVolume() const {
  return MIX_GetMixerGain(getCPtr());
}

void Mixer::setSpeed(float ratio) {
  MIX_SetMixerFrequencyRatio(getCPtr(), std::clamp(ratio, 0.01f, 100.0f));
}

float Mixer::getSpeed() const {
  return MIX_GetMixerFrequencyRatio(getCPtr());
}

void Mixer::stopAll(Sint64 fadeOutMs) {
  MIX_StopAllTracks(getCPtr(), std::max<Sint64>(fadeOutMs, 0));
}

void Mixer::pauseAll() {
  MIX_PauseAllTracks(getCPtr());
}

void Mixer::resumeAll() {
  MIX_ResumeAllTracks(getCPtr());
}

void Mixer::playOnce(const std::shared_ptr<Audio> &audio) {
  if (audio) {
    MIX_PlayAudio(getCPtr(), audio->getCPtr());
  }
}

void Mixer::playTag(const std::string &tag, const PlayOptions &options) {
  SDL_PropertiesID props = toProperties(options);
  MIX_PlayTag(getCPtr(), tag.c_str(), props);
  SDL_DestroyProperties(props);
}

void Mixer::stopTag(const std::string &tag, Sint64 fadeOutMs) {
  MIX_StopTag(getCPtr(), tag.c_str(), std::max<Sint64>(fadeOutMs, 0));
}

void Mixer::pauseTag(const std::string &tag) {
  MIX_PauseTag(getCPtr(), tag.c_str());
}

void Mixer::resumeTag(const std::string &tag) {
  MIX_ResumeTag(getCPtr(), tag.c_str());
}

void Mixer::setTagVolume(const std::string &tag, float gain) {
  tagVolumes[tag] = std::max(gain, 0.0f);

  int count = 0;
  MIX_Track **tracks = MIX_GetTaggedTracks(getCPtr(), tag.c_str(), &count);
  if (!tracks) {
    return;
  }
  for (int i = 0; i < count; ++i) {
    if (Track *track = Track::fromCPtr(tracks[i])) {
      track->applyVolume();
    }
  }
  SDL_free(tracks);
}

float Mixer::getTagVolume(const std::string &tag) const {
  auto found = tagVolumes.find(tag);
  return found == tagVolumes.end() ? 1.0f : found->second;
}

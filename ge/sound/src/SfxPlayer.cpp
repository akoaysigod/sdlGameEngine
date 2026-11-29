#include "../include/ge/SfxPlayer.h"

#include "../include/ge/Audio.h"
#include "../include/ge/Mixer.h"

#include <algorithm>

using ge::SfxPlayer;
using ge::Track;

SfxPlayer::SfxPlayer(std::shared_ptr<Mixer> mixer, const std::string &path, std::size_t maxVoices):
  SfxPlayer(mixer, Audio::init(mixer, path, Audio::Load::Decode), maxVoices) {}

SfxPlayer::SfxPlayer(std::shared_ptr<Mixer> mixer, std::shared_ptr<Audio> audio, std::size_t maxVoices):
  mixer(std::move(mixer)),
  sfx(std::move(audio)),
  maxVoices(std::max<std::size_t>(maxVoices, 1)) {}

// An idle voice if there is one, else a new voice while under maxVoices,
// else the next voice round-robin (restarting it).
Track* SfxPlayer::acquireVoice() {
  for (auto &voice: voices) {
    if (!voice->isPlaying() && !voice->isPaused()) {
      return voice.get();
    }
  }

  if (voices.size() < maxVoices) {
    auto voice = std::make_unique<Track>(mixer, sfx);
    if (!voice->getCPtr()) {
      return nullptr;
    }
    voice->tag(Mixer::SFX_TAG);
    voices.push_back(std::move(voice));
    return voices.back().get();
  }

  Track *voice = voices[nextVoice].get();
  nextVoice = (nextVoice + 1) % voices.size();
  return voice;
}

Track* SfxPlayer::play(const PlayOptions &options) {
  if (!sfx || !mixer) {
    return nullptr;
  }
  Track *voice = acquireVoice();
  if (!voice) {
    return nullptr;
  }
  // Undo per-copy tweaks from the voice's previous use.
  voice->setVolume(gain);
  voice->setSpeed(1.0f);
  voice->clearSpatial();
  voice->play(options);  // restarts from the beginning if already playing
  return voice;
}

void SfxPlayer::stop(Sint64 fadeOutMs) {
  for (auto &voice: voices) {
    voice->stop(fadeOutMs);
  }
}

void SfxPlayer::setVolume(float gain) {
  this->gain = std::max(gain, 0.0f);
  for (auto &voice: voices) {
    voice->setVolume(this->gain);
  }
}

float SfxPlayer::getVolume() const {
  return gain;
}

std::size_t SfxPlayer::getMaxVoices() const {
  return maxVoices;
}

std::size_t SfxPlayer::getVoiceCount() const {
  return voices.size();
}

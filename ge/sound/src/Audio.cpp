#include "../include/ge/Audio.h"

#include "../include/ge/Mixer.h"

#include <iostream>

using ge::Audio;

namespace {
MIX_Mixer* cMixer(const std::shared_ptr<ge::Mixer> &mixer) {
  return mixer ? mixer->getCPtr() : nullptr;
}

std::shared_ptr<Audio> wrap(MIX_Audio *audio) {
  if (!audio) {
    return nullptr;
  }
  // MIX_Audio is refcounted internally, so this is safe even while a track still uses it.
  return std::make_shared<Audio>(std::shared_ptr<MIX_Audio>(audio, MIX_DestroyAudio));
}
}

Audio::Audio(std::shared_ptr<MIX_Audio> audio): audio(std::move(audio)) {}

std::shared_ptr<Audio> Audio::init(const std::shared_ptr<Mixer> &mixer,
                                   const std::string &path,
                                   Load load) {
  MIX_Audio *audio = MIX_LoadAudio(cMixer(mixer), path.c_str(), load == Load::Decode);
  if (!audio) {
    std::cout << "Failed to load audio '" << path << "': " << SDL_GetError() << std::endl;
  }
  return wrap(audio);
}

std::shared_ptr<Audio> Audio::sine(const std::shared_ptr<Mixer> &mixer,
                                   int hz,
                                   float amplitude,
                                   Sint64 ms) {
  MIX_Audio *audio = MIX_CreateSineWaveAudio(cMixer(mixer), hz, amplitude, ms);
  if (!audio) {
    std::cout << "Failed to create sine wave: " << SDL_GetError() << std::endl;
  }
  return wrap(audio);
}

Sint64 Audio::getDurationMs() const {
  Sint64 frames = MIX_GetAudioDuration(getCPtr());
  if (frames < 0) {
    return -1;
  }
  return MIX_AudioFramesToMS(getCPtr(), frames);
}

std::string Audio::getTitle() const {
  return getMetadata(MIX_PROP_METADATA_TITLE_STRING);
}

std::string Audio::getArtist() const {
  return getMetadata(MIX_PROP_METADATA_ARTIST_STRING);
}

std::string Audio::getAlbum() const {
  return getMetadata(MIX_PROP_METADATA_ALBUM_STRING);
}

MIX_Audio* Audio::getCPtr() const {
  return audio.get();
}

std::string Audio::getMetadata(const char *property) const {
  SDL_PropertiesID props = MIX_GetAudioProperties(getCPtr());
  const char *value = SDL_GetStringProperty(props, property, "");
  return value ? value : "";
}

#include "../include/ge/Track.h"

#include "../include/ge/Audio.h"
#include "../include/ge/Mixer.h"
#include "PlayOptionsProps.h"

#include <algorithm>
#include <utility>

using ge::Track;

namespace {
// Track property holding the owning ge::Track, so Mixer can find it from a MIX_Track.
const char *OWNER_PROPERTY = "ge.track";
}

Track::Track(std::shared_ptr<Mixer> mixer, std::shared_ptr<Audio> audio):
  mixer(std::move(mixer)),
  track(MIX_CreateTrack(this->mixer ? this->mixer->getCPtr() : nullptr), MIX_DestroyTrack) {
  SDL_SetPointerProperty(MIX_GetTrackProperties(getCPtr()), OWNER_PROPERTY, this);
  setAudio(std::move(audio));
}

Track::~Track() {
  MIX_SetTrackStoppedCallback(getCPtr(), nullptr, nullptr);
}

void Track::setAudio(std::shared_ptr<Audio> audio) {
  this->audio = std::move(audio);
  MIX_SetTrackAudio(getCPtr(), this->audio ? this->audio->getCPtr() : nullptr);
}

std::shared_ptr<ge::Audio> Track::getAudio() const {
  return audio;
}

void Track::play(const PlayOptions &options) {
  SDL_PropertiesID props = toProperties(options);
  MIX_PlayTrack(getCPtr(), props);
  SDL_DestroyProperties(props);
}

void Track::stop(Sint64 fadeOutMs) {
  MIX_StopTrack(getCPtr(), toFrames(std::max<Sint64>(fadeOutMs, 0)));
}

void Track::pause() {
  MIX_PauseTrack(getCPtr());
}

void Track::resume() {
  MIX_ResumeTrack(getCPtr());
}

bool Track::isPlaying() const {
  return MIX_TrackPlaying(getCPtr());
}

bool Track::isPaused() const {
  return MIX_TrackPaused(getCPtr());
}

void Track::setVolume(float gain) {
  volume = std::max(gain, 0.0f);
  applyVolume();
}

float Track::getVolume() const {
  return volume;
}

void Track::setLoops(int loops) {
  MIX_SetTrackLoops(getCPtr(), loops);
}

int Track::getLoops() const {
  return MIX_GetTrackLoops(getCPtr());
}

void Track::setPositionMs(Sint64 ms) {
  MIX_SetTrackPlaybackPosition(getCPtr(), toFrames(std::max<Sint64>(ms, 0)));
}

Sint64 Track::getPositionMs() const {
  return toMs(MIX_GetTrackPlaybackPosition(getCPtr()));
}

Sint64 Track::getRemainingMs() const {
  Sint64 frames = MIX_GetTrackRemaining(getCPtr());
  return frames < 0 ? -1 : toMs(frames);
}

Sint64 Track::getFadeRemainingMs() const {
  Sint64 frames = MIX_GetTrackFadeFrames(getCPtr());
  return frames < 0 ? -toMs(-frames) : toMs(frames);
}

void Track::setSpeed(float ratio) {
  MIX_SetTrackFrequencyRatio(getCPtr(), std::clamp(ratio, 0.01f, 100.0f));
}

float Track::getSpeed() const {
  return MIX_GetTrackFrequencyRatio(getCPtr());
}

void Track::setPan(float pan) {
  pan = std::clamp(pan, -1.0f, 1.0f);
  setStereo(pan > 0.0f ? 1.0f - pan : 1.0f,
            pan < 0.0f ? 1.0f + pan : 1.0f);
}

void Track::setStereo(float left, float right) {
  const MIX_StereoGains gains = {std::max(left, 0.0f), std::max(right, 0.0f)};
  MIX_SetTrackStereo(getCPtr(), &gains);
}

void Track::set3DPosition(float x, float y, float z) {
  const MIX_Point3D position = {x, y, z};
  MIX_SetTrack3DPosition(getCPtr(), &position);
}

MIX_Point3D Track::get3DPosition() const {
  MIX_Point3D position = {0.0f, 0.0f, 0.0f};
  MIX_GetTrack3DPosition(getCPtr(), &position);
  return position;
}

void Track::clearSpatial() {
  MIX_SetTrackStereo(getCPtr(), nullptr);
}

void Track::tag(const std::string &name) {
  MIX_TagTrack(getCPtr(), name.c_str());
  applyVolume();
}

void Track::untag(const std::string &name) {
  MIX_UntagTrack(getCPtr(), name.c_str());
  applyVolume();
}

std::vector<std::string> Track::getTags() const {
  std::vector<std::string> result;
  int count = 0;
  char **tags = MIX_GetTrackTags(getCPtr(), &count);
  if (tags) {
    result.assign(tags, tags + count);
    SDL_free(tags);
  }
  return result;
}

void Track::setOnStopped(std::function<void()> callback) {
  // Detach first so the audio thread never sees the std::function mid-assignment.
  MIX_SetTrackStoppedCallback(getCPtr(), nullptr, nullptr);
  onStopped = std::move(callback);
  if (onStopped) {
    MIX_SetTrackStoppedCallback(getCPtr(), stoppedTrampoline, this);
  }
}

MIX_Track* Track::getCPtr() const {
  return track.get();
}

void Track::applyVolume() {
  float gain = volume;
  if (mixer) {
    for (const auto &name: getTags()) {
      gain *= mixer->getTagVolume(name);
    }
  }
  MIX_SetTrackGain(getCPtr(), gain);
}

Track* Track::fromCPtr(MIX_Track *track) {
  return static_cast<Track *>(
    SDL_GetPointerProperty(MIX_GetTrackProperties(track), OWNER_PROPERTY, nullptr));
}

// 0 when the track has no audio (SDL returns -1), so callers can pass it straight on.
Sint64 Track::toFrames(Sint64 ms) const {
  return ms <= 0 ? 0 : std::max<Sint64>(MIX_TrackMSToFrames(getCPtr(), ms), 0);
}

Sint64 Track::toMs(Sint64 frames) const {
  return frames == 0 ? 0 : MIX_TrackFramesToMS(getCPtr(), frames);
}

void SDLCALL Track::stoppedTrampoline(void *userdata, MIX_Track *) {
  auto *self = static_cast<Track *>(userdata);
  if (self->onStopped) {
    self->onStopped();
  }
}

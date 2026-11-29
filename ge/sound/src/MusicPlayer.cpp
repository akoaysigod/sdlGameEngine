#include "../include/ge/MusicPlayer.h"

#include "../include/ge/Audio.h"
#include "../include/ge/Mixer.h"

#include <algorithm>

using ge::MusicPlayer;

MusicPlayer::MusicPlayer(std::shared_ptr<Mixer> mixer, const std::string &path):
  MusicPlayer(mixer, Audio::init(mixer, path, Audio::Load::Stream)) {}

MusicPlayer::MusicPlayer(std::shared_ptr<Mixer> mixer, std::shared_ptr<Audio> audio):
  mixer(mixer),
  music(mixer, std::move(audio)) {
  music.tag(Mixer::MUSIC_TAG);
}

void MusicPlayer::play(const PlayOptions &options) {
  if (isPaused()) {
    music.resume();
    return;
  }
  // A track fading out still counts as playing, but should restart.
  if ((isPlaying() && music.getFadeRemainingMs() >= 0) || !music.getAudio() || !mixer) {
    return;
  }

  // Exclusive by design: one song at a time, crossfading when fadeInMs is set.
  stopOtherMusic(options.fadeInMs);
  music.play(options);
}

void MusicPlayer::pause() {
  if (isPlaying()) {
    music.pause();
  }
}

void MusicPlayer::resume() {
  music.resume();
}

void MusicPlayer::stop(Sint64 fadeOutMs) {
  music.stop(fadeOutMs);
}

void MusicPlayer::setVolume(float gain) {
  music.setVolume(gain);
}

float MusicPlayer::getVolume() const {
  return music.getVolume();
}

bool MusicPlayer::isPlaying() const {
  return music.isPlaying();
}

bool MusicPlayer::isPaused() const {
  return music.isPaused();
}

ge::Track& MusicPlayer::track() {
  return music;
}

const ge::Track& MusicPlayer::track() const {
  return music;
}

void MusicPlayer::stopOtherMusic(Sint64 fadeOutMs) {
  int count = 0;
  MIX_Track **tracks = MIX_GetTaggedTracks(mixer->getCPtr(), Mixer::MUSIC_TAG, &count);
  if (!tracks) {
    return;
  }
  for (int i = 0; i < count; ++i) {
    MIX_Track *other = tracks[i];
    if (other == music.getCPtr()) {
      continue;
    }
    // A paused track can't fade (it isn't mixing), so it stops at once.
    Sint64 frames = (fadeOutMs > 0 && !MIX_TrackPaused(other))
        ? std::max<Sint64>(MIX_TrackMSToFrames(other, fadeOutMs), 0)
        : 0;
    MIX_StopTrack(other, frames);
  }
  SDL_free(tracks);
}

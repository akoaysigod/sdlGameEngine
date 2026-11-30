#pragma once

#include <SDL3/SDL_stdinc.h>

namespace ge {
  // How a Track starts playing. The defaults match SDL3_mixer's: play once from the
  // start at full volume. Designated initializers make call sites read well:
  //   track.play({.loops = -1, .fadeInMs = 500});
  // All times are milliseconds; use Track::getCPtr() for sample-frame precision.
  struct PlayOptions {
    // Extra times to repeat after the first play. 0 plays once, -1 loops forever.
    int loops = 0;
    // Where playback starts.
    Sint64 startMs = 0;
    // Stop after this much audio has played (across loops). -1 for no limit.
    Sint64 maxMs = -1;
    // Where each loop restarts from, so an intro can play once before the loop.
    Sint64 loopStartMs = 0;
    // Fade from fadeInStartGain up to the track's volume over this long.
    Sint64 fadeInMs = 0;
    float fadeInStartGain = 0.0f;
    // Silence added after the audio ends, before the track counts as stopped.
    Sint64 appendSilenceMs = 0;
    // Stop when the input runs out of data instead of waiting for more. Only matters
    // for inputs that can grow, such as an SDL_AudioStream set through getCPtr().
    bool haltWhenExhausted = false;
  };
}

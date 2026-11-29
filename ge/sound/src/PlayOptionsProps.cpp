#include "PlayOptionsProps.h"

#include <SDL3_mixer/SDL_mixer.h>

SDL_PropertiesID ge::toProperties(const PlayOptions &options) {
  const PlayOptions defaults;
  SDL_PropertiesID props = SDL_CreateProperties();
  if (!props) {
    return 0;
  }

  if (options.loops != defaults.loops) {
    SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, options.loops);
  }
  if (options.startMs != defaults.startMs) {
    SDL_SetNumberProperty(props, MIX_PROP_PLAY_START_MILLISECOND_NUMBER, options.startMs);
  }
  if (options.maxMs != defaults.maxMs) {
    SDL_SetNumberProperty(props, MIX_PROP_PLAY_MAX_MILLISECONDS_NUMBER, options.maxMs);
  }
  if (options.loopStartMs != defaults.loopStartMs) {
    SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOP_START_MILLISECOND_NUMBER, options.loopStartMs);
  }
  if (options.fadeInMs != defaults.fadeInMs) {
    SDL_SetNumberProperty(props, MIX_PROP_PLAY_FADE_IN_MILLISECONDS_NUMBER, options.fadeInMs);
  }
  if (options.fadeInStartGain != defaults.fadeInStartGain) {
    SDL_SetFloatProperty(props, MIX_PROP_PLAY_FADE_IN_START_GAIN_FLOAT, options.fadeInStartGain);
  }
  if (options.appendSilenceMs != defaults.appendSilenceMs) {
    SDL_SetNumberProperty(props, MIX_PROP_PLAY_APPEND_SILENCE_MILLISECONDS_NUMBER,
                          options.appendSilenceMs);
  }
  if (options.haltWhenExhausted != defaults.haltWhenExhausted) {
    SDL_SetBooleanProperty(props, MIX_PROP_PLAY_HALT_WHEN_EXHAUSTED_BOOLEAN,
                           options.haltWhenExhausted);
  }
  return props;
}

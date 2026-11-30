#pragma once

#include "../include/ge/PlayOptions.h"

#include <SDL3/SDL_properties.h>

namespace ge {
  // Builds the SDL_PropertiesID that MIX_PlayTrack / MIX_PlayTag take, setting only
  // fields that differ from the defaults. The caller destroys it with
  // SDL_DestroyProperties. Returns 0 on failure.
  SDL_PropertiesID toProperties(const PlayOptions &options);
}

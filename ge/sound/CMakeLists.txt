add_library(sound
  src/MediaLoader.cpp
  src/MusicPlayer.cpp
  src/SfxPlayer.cpp
)
target_include_directories(sound
  PUBLIC include/
)
target_link_libraries(sound
  PUBLIC SDL3_mixer::SDL3_mixer
)

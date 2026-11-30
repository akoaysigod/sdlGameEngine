add_library(sound
  src/Audio.cpp
  src/Mixer.cpp
  src/MusicPlayer.cpp
  src/PlayOptionsProps.cpp
  src/SfxPlayer.cpp
  src/Track.cpp
)
target_include_directories(sound
  PUBLIC include/
)
target_link_libraries(sound
  PUBLIC SDL3::SDL3
  PUBLIC SDL3_mixer::SDL3_mixer
)

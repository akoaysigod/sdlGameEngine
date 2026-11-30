add_library(init
  src/Init.cpp
)
target_include_directories(init
  PUBLIC include/
)
target_link_libraries(init
  PUBLIC SDL3::SDL3
  PRIVATE SDL3_ttf::SDL3_ttf
  PRIVATE SDL3_mixer::SDL3_mixer
)

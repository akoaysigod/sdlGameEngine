add_library(rendering
  src/Font.cpp
  src/Renderer.cpp
  src/SpriteAtlas.cpp
  src/SpriteAtlasEntry.cpp
  src/Texture.cpp
  src/Window.cpp
)
target_include_directories(rendering
  PUBLIC include/
)
target_link_libraries(rendering
  PUBLIC SDL3::SDL3
  PRIVATE SDL3_image::SDL3_image
  PUBLIC SDL3_ttf::SDL3_ttf
)

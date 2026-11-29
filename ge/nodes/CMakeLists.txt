add_library(nodes
  src/CameraNode.cpp
  src/Node.cpp
  src/RectNode.cpp
  src/Scene.cpp
  src/SpriteNode.cpp
)
target_include_directories(nodes
  PUBLIC include/
)
target_link_libraries(nodes
  PUBLIC SDL3::SDL3
  PUBLIC utils
)

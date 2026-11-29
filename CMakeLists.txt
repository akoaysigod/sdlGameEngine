cmake_minimum_required(VERSION 3.16)

project(sdl-game-engine)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${PROJECT_SOURCE_DIR}/cmake")

set(EXECUTABLE_OUTPUT_PATH .)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_CXX_EXTENSIONS NO)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)
find_package(SDL3_ttf REQUIRED)
find_package(SDL3_mixer REQUIRED)

if(UNIX AND NOT APPLE)
  # ge/utils/include/ge/UUID.h uses libuuid on Linux (apt install uuid-dev)
  find_package(libuuid REQUIRED)
endif()

add_subdirectory(ge/)

add_library(${PROJECT_NAME} nothing.cpp)

target_link_libraries(
  ${PROJECT_NAME}
  PUBLIC SDL3::SDL3
  PRIVATE SDL3_image::SDL3_image
  PUBLIC SDL3_ttf::SDL3_ttf
  PUBLIC init
  PUBLIC nodes
  PUBLIC actions
  PUBLIC rendering
  PUBLIC sound
  PUBLIC utils
)

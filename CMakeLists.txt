cmake_minimum_required(VERSION 3.16)

project(sdl-game-engine)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${PROJECT_SOURCE_DIR}/cmake")

set(EXECUTABLE_OUTPUT_PATH .)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_CXX_EXTENSIONS NO)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)
find_package(SDL3_ttf REQUIRED)

if(UNIX AND NOT APPLE)
  # ge/utils/include/ge/UUID.h uses libuuid on Linux (apt install uuid-dev)
  find_package(libuuid REQUIRED)
endif()

option(USE_SDL_MIXER "Enable SDL3_mixer audio support" OFF)
if(USE_SDL_MIXER)
  find_package(SDL3_mixer REQUIRED)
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
  PUBLIC utils
)
if(USE_SDL_MIXER)
  target_link_libraries(${PROJECT_NAME} PRIVATE SDL3_mixer::SDL3_mixer PUBLIC sound)
  target_compile_definitions(${PROJECT_NAME} PUBLIC GE_USE_MIXER)
endif()

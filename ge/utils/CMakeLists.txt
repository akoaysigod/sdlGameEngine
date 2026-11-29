add_library(utils
  src/GameTimer.cpp
  src/Point.cpp
)
target_include_directories(utils
  PUBLIC include/
)
target_link_libraries(utils
  PUBLIC SDL3::SDL3
)

# UUID.h is header-only, so its platform library must propagate to consumers
if(APPLE)
  find_library(CFLIB CoreFoundation)
  target_link_libraries(utils PUBLIC ${CFLIB})
elseif(UNIX)
  target_link_libraries(utils PUBLIC LibUUID::UUID)
elseif(WIN32)
  target_link_libraries(utils PUBLIC ole32)  # CoCreateGuid
endif()

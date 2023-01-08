add_library(libbt INTERFACE)
target_include_directories(libbt INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
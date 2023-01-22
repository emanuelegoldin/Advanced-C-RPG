cmake_minimum_required(VERSION 3.13)
project(RPG DESCRIPTION "RPG assignment for advanced c++ course" VERSION "0.0.1")

# compile flags
add_library(compile_flags INTERFACE)
target_compile_options(compile_flags INTERFACE -Wall -Wextra -Werror -Wpedantic -std=c++20
  $<$<CONFIG:RELEASE>:-O3>
  $<$<CONFIG:DEBUG>:-O0>
  $<$<CONFIG:DEBUG>:-g>
)

Include(FetchContent)

# sfml
find_package(SFML 2.5 COMPONENTS graphics audio window system REQUIRED)

# RapidJSON
find_package(RapidJSON REQUIRED)

# tomlplusplus
message(STATUS "Fetching tomlplusplus")
include(FetchContent)
FetchContent_Declare(
  tomlplusplus
  GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
  GIT_TAG v3.2.0
)
FetchContent_MakeAvailable(tomlplusplus)

# fmt
message(STATUS "Fetching fmt")
include(FetchContent)
FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt.git
  GIT_TAG 9.1.0
)
FetchContent_MakeAvailable(fmt)

# catch2
message(STATUS "Fetching Catch2")
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.1.0
)
FetchContent_MakeAvailable(Catch2)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(CTest)
include(Catch)

# copy assets to build directory
file(COPY config DESTINATION .)
file(COPY fonts DESTINATION .)
file(COPY assets DESTINATION .)

# add definition in order to locate resources using an absolute path
add_compile_definitions(RESOURCE_PATH_PREFIX="${CMAKE_BINARY_DIR}")

# define where build artefacts are stored
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_TEST_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/test)

# components (Note: order is important)
add_subdirectory(src/config)
add_subdirectory(src/persistence)
add_subdirectory(src/items)
add_subdirectory(src/behaviors)
add_subdirectory(src/audio)
add_subdirectory(src/entities)
add_subdirectory(src/map)
add_subdirectory(src/gui)
add_subdirectory(src/states)
add_subdirectory(src/main)

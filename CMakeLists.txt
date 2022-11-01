cmake_minimum_required(VERSION 3.13)
project(RPG DESCRIPTION "RPG assignment for advanced c++ course" VERSION "0.0.1")

# compile flags
add_library(compile_flags INTERFACE)
target_compile_options(compile_flags INTERFACE -Wall -Wextra -Werror -Wpedantic -std=c++20
    $<$<CONFIG:RELEASE>:-O3>
    $<$<CONFIG:DEBUG>:-O0>
    $<$<CONFIG:DEBUG>:-g>
)

# sfml
find_package(SFML 2.5 COMPONENTS graphics audio window system REQUIRED)
find_package(RapidJSON REQUIRED)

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

# components (Note: order is important)
add_subdirectory(src/utils)
add_subdirectory(src/map)
add_subdirectory(src/states)
add_subdirectory(src/gui)
add_subdirectory(src/entities)
add_subdirectory(src/main)

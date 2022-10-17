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

# components
add_subdirectory(states)
add_subdirectory(gui)
add_subdirectory(entities)

# compile main application
add_executable(rpg main.cpp Game.cpp Game.h)
target_include_directories(rpg PRIVATE states/ gui/ entities/)
target_link_libraries(rpg INTERFACE compile_flags PUBLIC libstates libgui libentities PRIVATE sfml-graphics sfml-window sfml-system sfml-audio)

# copy assets to build directory
file(COPY config DESTINATION .)
file(COPY fonts DESTINATION .)
file(COPY assets DESTINATION .)

add_library(libaudio OBJECT src/MusicService.cpp src/SfxService.cpp)
target_link_libraries(libaudio INTERFACE compile_flags PUBLIC libconfig sfml-audio)
target_include_directories(libaudio PUBLIC include/)
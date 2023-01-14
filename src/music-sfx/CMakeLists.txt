add_library(libmusicsfx OBJECT src/MusicService.cpp)
target_link_libraries(libmusicsfx INTERFACE compile_flags PUBLIC libconfig)
target_include_directories(libmusicsfx PUBLIC include/)
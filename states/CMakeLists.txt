add_library(libstates OBJECT GameState.cpp MainMenuState.cpp State.cpp)
target_include_directories(libstates PRIVATE ../entities ../gui .)
target_link_libraries(libstates INTERFACE compile_flags)

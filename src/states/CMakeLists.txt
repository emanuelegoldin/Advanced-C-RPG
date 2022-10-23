add_library(libstates OBJECT src/State.cpp src/MainMenuState.cpp src/GameState.cpp)
target_link_libraries(libstates INTERFACE compile_flags PRIVATE libentities libgui)
target_include_directories(libstates PUBLIC include/)

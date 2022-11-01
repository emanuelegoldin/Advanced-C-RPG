add_library(libstates OBJECT src/State.cpp src/MainMenuState.cpp src/GameState.cpp)
target_link_libraries(libstates INTERFACE compile_flags PRIVATE libutils libentities libgui libmap)
target_include_directories(libstates PUBLIC include/)

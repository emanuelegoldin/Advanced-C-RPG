add_executable(rpg src/main.cpp src/Game.cpp src/GameConfig.cpp)
target_include_directories(rpg PUBLIC include/)
target_link_libraries(rpg INTERFACE compile_flags PUBLIC libstates libgui libmap libconfig libentities PRIVATE sfml-graphics sfml-window sfml-system sfml-audio)

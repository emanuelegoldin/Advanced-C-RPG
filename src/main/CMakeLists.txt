add_executable(rpg src/main.cpp src/Game.cpp)
target_include_directories(rpg PUBLIC include/)
target_link_libraries(rpg INTERFACE compile_flags PUBLIC libstates libpersistence libgui libitems libmap libaudio libconfig libentities libbt PRIVATE sfml-graphics sfml-window sfml-system sfml-audio)

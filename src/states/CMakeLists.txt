add_library(libstates OBJECT src/State.cpp src/MainMenuState.cpp src/GameState.cpp src/CombatMenuState.cpp src/CombatState.cpp src/DialogState.cpp)
target_link_libraries(libstates INTERFACE compile_flags PUBLIC libconfig libentities libitems libgui libmusicsfx libmap sfml-graphics)
target_include_directories(libstates PUBLIC include/)

add_executable(test-states test/TestGameState.cpp test/SfmlEventGenerator.cpp test/TestMainMenuState.cpp)
set_target_properties(test-states PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_TEST_OUTPUT_DIRECTORY})
target_include_directories(test-states PRIVATE include/)
target_link_libraries(test-states INTERFACE compile_flags PRIVATE libstates libgui libmusicsfx libmap libconfig libentities libitems Catch2::Catch2WithMain)
catch_discover_tests(test-states)

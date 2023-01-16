add_library(libstates OBJECT
    src/State.cpp
    src/MainMenuState.cpp
    src/GameState.cpp
    src/CombatState.cpp
)
target_link_libraries(libstates INTERFACE compile_flags PUBLIC libconfig libentities libitems libgui libaudio libbt libmap sfml-graphics fmt::fmt)
target_include_directories(libstates PUBLIC include/)

add_executable(test-states test/TestGameState.cpp test/SfmlEventGenerator.cpp test/TestMainMenuState.cpp)
set_target_properties(test-states PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_TEST_OUTPUT_DIRECTORY})
target_include_directories(test-states PRIVATE include/)
target_link_libraries(test-states INTERFACE compile_flags PRIVATE libstates libgui libaudio libmap libconfig libentities libitems libbt Catch2::Catch2WithMain)
catch_discover_tests(test-states)

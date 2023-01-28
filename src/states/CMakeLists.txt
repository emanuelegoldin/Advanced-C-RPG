add_library(libstates OBJECT
    src/State.cpp
    src/MenuState.cpp
    src/MainMenuState.cpp
    src/GameOverState.cpp
    src/GameState.cpp
    src/CombatState.cpp
    src/SaveSelectionState.cpp
    src/PauseMenuState.cpp
)
target_link_libraries(libstates INTERFACE compile_flags PUBLIC libconfig libpersistence libentities libitems libgui libaudio libbt libmap sfml-graphics fmt::fmt)
target_include_directories(libstates PUBLIC include/)

add_executable(test-states test/SfmlEventGenerator.cpp)
set_target_properties(test-states PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_TEST_OUTPUT_DIRECTORY})
target_include_directories(test-states PRIVATE include/)
target_link_libraries(test-states INTERFACE compile_flags PRIVATE libstates libpersistence libgui libaudio libmap libconfig libentities libitems libbt Catch2::Catch2WithMain)
catch_discover_tests(test-states)

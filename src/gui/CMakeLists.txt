add_library(libgui OBJECT src/Button.cpp src/DialogBox.cpp src/UiComponent.cpp src/InventoryDialog.cpp src/ItemCell.cpp src/InventoryItemInfoBox.cpp src/SelectionDialog.cpp src/InteractDialog.cpp)
target_link_libraries(libgui INTERFACE compile_flags PUBLIC sfml-graphics fmt::fmt PRIVATE libconfig libaudio libentities libitems)
target_include_directories(libgui PUBLIC include/)

add_executable(test-gui test/ButtonTest.cpp)
set_target_properties(test-gui PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_TEST_OUTPUT_DIRECTORY})
target_include_directories(test-gui PRIVATE include/)
target_link_libraries(test-gui INTERFACE compile_flags PRIVATE Catch2::Catch2WithMain libconfig libaudio libentities libitems libgui)
catch_discover_tests(test-gui)

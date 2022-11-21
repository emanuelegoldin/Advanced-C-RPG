add_library(libgui OBJECT src/UiComponent.cpp src/Button.cpp src/Font.cpp src/DialogBox.cpp)
target_link_libraries(libgui INTERFACE compile_flags PUBLIC sfml-graphics PRIVATE libutils libentities)
target_include_directories(libgui PUBLIC include/)

add_executable(test-gui test/FontTest.cpp)
set_target_properties(test-gui PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_TEST_OUTPUT_DIRECTORY})
target_include_directories(test-gui PRIVATE include/)
target_link_libraries(test-gui INTERFACE compile_flags PRIVATE Catch2::Catch2WithMain libutils libgui)
catch_discover_tests(test-gui)

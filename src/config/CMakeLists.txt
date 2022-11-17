add_library(libconfig OBJECT src/ResourcePath.cpp src/GameConfig.cpp src/ResourceLoader.cpp)
target_link_libraries(libconfig INTERFACE compile_flags PUBLIC tomlplusplus::tomlplusplus sfml-graphics)
target_include_directories(libconfig PUBLIC include/)

add_executable(test-config test/ResourcePathTest.cpp)
set_target_properties(test-config PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_TEST_OUTPUT_DIRECTORY})
target_include_directories(test-config PRIVATE include/)
target_link_libraries(test-config INTERFACE compile_flags PRIVATE Catch2::Catch2WithMain libconfig)
catch_discover_tests(test-config)

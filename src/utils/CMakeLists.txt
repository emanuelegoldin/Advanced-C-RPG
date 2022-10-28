add_library(libutils OBJECT src/ResourcePath.cpp)
target_link_libraries(libutils INTERFACE compile_flags)
target_include_directories(libutils PUBLIC include/)

add_executable(test-utils test/ResourcePathTest.cpp)
set_target_properties(test-utils PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_TEST_OUTPUT_DIRECTORY})
target_include_directories(test-utils PRIVATE include/)
target_link_libraries(test-utils INTERFACE compile_flags PRIVATE Catch2::Catch2WithMain libutils)
catch_discover_tests(test-utils)

add_library(libentities OBJECT src/Entity.cpp src/CollidableEntity.cpp src/Hitbox.cpp src/Item.cpp src/Player.cpp src/Slime.cpp src/Animation.cpp src/Inventory.cpp)
target_link_libraries(libentities INTERFACE compile_flags PUBLIC sfml-graphics PRIVATE libconfig)
target_include_directories(libentities PUBLIC include/)

add_executable(test-entities test/PlayerTest.cpp)
set_target_properties(test-entities PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_TEST_OUTPUT_DIRECTORY})
target_include_directories(test-entities PRIVATE include/)
target_link_libraries(test-entities INTERFACE compile_flags PRIVATE libconfig libitems libentities Catch2::Catch2WithMain)
catch_discover_tests(test-entities)

add_library(libitems OBJECT src/Item.cpp src/ItemLoader.cpp src/HealingPotion.cpp src/Weapon.cpp src/Armor.cpp src/HeadArmor.cpp src/BodyArmor.cpp src/LegArmor.cpp)
target_link_libraries(libitems INTERFACE compile_flags PUBLIC libentities libconfig libpersistence fmt::fmt)
target_include_directories(libitems PUBLIC include/)

add_executable(test-items test/ItemTest.cpp)
set_target_properties(test-items PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_TEST_OUTPUT_DIRECTORY})
target_include_directories(test-items PRIVATE include/)
target_link_libraries(test-items INTERFACE compile_flags PRIVATE libentities libconfig libpersistence libaudio libitems Catch2::Catch2WithMain)
catch_discover_tests(test-items)

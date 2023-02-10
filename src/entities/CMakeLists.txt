add_library(libentities OBJECT
    src/Entity.cpp
    src/CollidableEntity.cpp
    src/Hitbox.cpp
    src/Player.cpp
    src/Animation.cpp
    src/enemies/Enemy.cpp
    src/enemies/BehavioralEnemy.cpp
    src/enemies/Slime.cpp
    src/enemies/MidBoss.cpp
    src/enemies/FinalBoss.cpp
    src/enemies/behaviors/combat/AttackBehavior.cpp
    src/enemies/behaviors/combat/BuffBehavior.cpp
    src/enemies/behaviors/combat/RestBehavior.cpp
    src/enemies/behaviors/entity/SlimeBehavior.cpp
    src/enemies/behaviors/entity/MidBossBehavior.cpp
    src/enemies/behaviors/entity/FinalBossBehavior.cpp
    src/Inventory.cpp
    src/npcs/Quest.cpp
    src/npcs/NPC.cpp
    src/npcs/Boney.cpp
    src/ItemObject.cpp
)
target_link_libraries(libentities INTERFACE compile_flags PUBLIC sfml-graphics fmt::fmt libaudio libbt libpersistence PRIVATE libconfig)
target_include_directories(libentities PUBLIC include/)

add_executable(test-entities test/PlayerTest.cpp)
set_target_properties(test-entities PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_TEST_OUTPUT_DIRECTORY})
target_include_directories(test-entities PRIVATE include/)
target_link_libraries(test-entities INTERFACE compile_flags PRIVATE libconfig libitems libentities libbt libaudio Catch2::Catch2WithMain)
catch_discover_tests(test-entities)

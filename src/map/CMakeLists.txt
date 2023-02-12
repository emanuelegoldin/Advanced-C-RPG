add_library(libmap OBJECT src/GameMap.cpp src/Map.cpp src/Layer.cpp src/LayerObject.cpp src/TileMap.cpp src/TileSet.cpp src/EntityManager.cpp)
target_link_libraries(libmap INTERFACE compile_flags PUBLIC libconfig libitems libentities libpersistence)
target_include_directories(libmap PUBLIC include/ ${RAPIDJSON_INCLUDE_DIR})

add_dependencies(libmap rapidjson)
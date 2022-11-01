add_library(libmap OBJECT src/Map.cpp src/Layer.cpp src/TileSet.cpp)
target_link_libraries(libmap INTERFACE compile_flags)
target_include_directories(libmap PUBLIC include/)
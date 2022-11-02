add_library(libentities OBJECT src/Entity.cpp src/Hitbox.cpp src/Player.cpp)
target_link_libraries(libentities INTERFACE compile_flags PRIVATE libutils)
target_include_directories(libentities PUBLIC include/)

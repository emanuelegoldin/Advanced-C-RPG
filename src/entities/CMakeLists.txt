add_library(libentities OBJECT src/Entity.cpp src/Player.cpp)
target_link_libraries(libentities INTERFACE compile_flags)
target_include_directories(libentities PUBLIC include/)

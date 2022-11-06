add_library(libentities OBJECT src/Entity.cpp src/Player.cpp src/Slime.cpp src/SelectionItem.cpp)
target_link_libraries(libentities INTERFACE compile_flags PRIVATE libutils)
target_include_directories(libentities PUBLIC include/)

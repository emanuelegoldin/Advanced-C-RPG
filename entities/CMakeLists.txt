add_library(libentities OBJECT Entity.cpp Player.cpp)
target_include_directories(libentities PUBLIC . ../states/)
target_link_libraries(libentities INTERFACE compile_flags)

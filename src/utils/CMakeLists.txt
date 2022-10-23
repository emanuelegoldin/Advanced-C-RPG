add_library(libutils OBJECT src/ResourcePath.cpp)
target_link_libraries(libutils INTERFACE compile_flags)
target_include_directories(libutils PUBLIC include/)

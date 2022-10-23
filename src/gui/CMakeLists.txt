add_library(libgui OBJECT src/Button.cpp src/Font.cpp)
target_link_libraries(libgui INTERFACE compile_flags)
target_include_directories(libgui PUBLIC include/)

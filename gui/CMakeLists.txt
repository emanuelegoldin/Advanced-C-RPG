add_library(libgui OBJECT Button.cpp Font.cpp)
target_link_libraries(libgui INTERFACE compile_flags)

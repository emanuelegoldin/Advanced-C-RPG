add_library(libgui OBJECT src/Button.cpp src/Font.cpp src/Selection.cpp src/DialogBox.cpp)
target_link_libraries(libgui INTERFACE compile_flags PRIVATE libutils libentities)
target_include_directories(libgui PUBLIC include/)

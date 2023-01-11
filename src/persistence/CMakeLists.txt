add_library(libpersistence OBJECT src/Save.cpp)
target_link_libraries(libpersistence INTERFACE compile_flags PUBLIC libconfig libitems libmap)
target_include_directories(libpersistence PUBLIC include/)

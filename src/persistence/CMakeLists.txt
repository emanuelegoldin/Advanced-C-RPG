add_library(libpersistence OBJECT src/Save.cpp)
target_link_libraries(libpersistence INTERFACE compile_flags PUBLIC libconfig)
target_include_directories(libpersistence PUBLIC include/)

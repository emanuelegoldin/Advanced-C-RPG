add_library(libbt OBJECT src/BehaviorTree.cpp src/Selector.cpp src/Succeeder.cpp)
target_include_directories(libbt PUBLIC include/)
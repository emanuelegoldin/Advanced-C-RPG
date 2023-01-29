# RPG

This repository contains an RPG game based on `SFML` for the course `Advanced C++` at the university of Innsbruck.

## Installation

Before installing make sure the following dependencies are fulfilled:

1. [cmake](https://cmake.org/) >= 3.19
2. [git](https://git-scm.com/) >= 2.20 (`git submodules` has to be recent enough in order to fetch dependencies)
3. `OpenAl` support
4. A `c++20` compliant compiler

All dependencies are fetched via cmake compilation should be as easy as:

```bash
cmake -S . -B build
cd build
make -j
```

assuming a Linux environment. In Windows it is recommended to use Visual Studio in order to compile the project.

## Execution

After building the project the binary application will be located in the `build/bin` directory, assuming that `build` was the build directory.
In order to launch the application execute `./bin/rpg config/config.toml`. The application requires as first argument the
configuration file which it uses in order to parse the game configuration.

Additionally to the application the test binaries will be compiled and stored in `build/test`.

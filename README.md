# RPG

This repository contains an RPG game based on `SFML` for the course `Advanced C++` at the university of Innsbruck.
The assignment was to implement a `RPG` based on the [uibk cpp lab rpg_specification](https://github.com/PeterTh/uibk_cpp_lab/blob/master/assignment/rpg_specification.md).

## Installation

Before installing make sure the following dependencies are fulfilled:

1. [cmake](https://cmake.org/) >= 3.19
2. [git](https://git-scm.com/) >= 2.20 (`git submodules` has to be recent enough in order to fetch dependencies)
3. `OpenAl` support
4. A `c++20` compliant compiler
5. Linux only: `SFML` requires additional libraries install via your package manager - e.g.

    ```bash
        sudo apt-get install libudev-dev libfreetype-dev libopenal-dev libvorbis-dev libflac-dev libx11-dev libxrandr-dev libopengl-dev libglx-dev mesa-common-dev
    ```

Once the prerequisites steps are taken all further dependencies are fetched via cmake, therefore, compilation should be as easy as:

```bash
cmake -S . -B build
cd build
make -j
```

assuming a Linux environment. In Windows it is recommended to use Visual Studio in order to compile the project.

## Execution

After building the project the binary application will be located in the `build/bin` directory, assuming that `build` was the build directory.
In order to launch the application execute `./bin/rpg config/config.toml`.
The positional argument is interpreted as the path to the game configuration. If no argument is provided a default value will be used.

Additionally to the application the test binaries will be compiled and stored in `build/test`.

## Dependencies

| Library | Version |
| ------- | ------- |
| [SFML](https://www.sfml-dev.org/) | v2.5.1 |
| [RapidJSON](https://github.com/Tencent/rapidjson) | v1.1.0 |
| [tomlplusplus](https://github.com/marzer/tomlplusplus.git) | v3.2.0 |
| [fmt](https://github.com/fmtlib/fmt.git) | v9.1.0 |
| [Catch2](https://github.com/catchorg/Catch2.git) | v3.1.0 |

## Controlls

- `w`, `a`, `s`, `d` : Moving forward, left, right, back respectively (in combat `a` and `d` are used to switch action)
- `Tab`, `i` : Open inventory
- `E` : Use/equip/unequip item, Acknowledge dialog box
- `Escape` : Open/close the pause menu
- `F1` : Debug menu (shows hitboxes if player is near enough)

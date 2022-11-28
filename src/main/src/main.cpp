#include <iostream>

#include "Game.h"

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <config_file>" << std::endl;
        return EXIT_FAILURE;
    }

    Game game(argv[1]);
    game.run();

    return EXIT_SUCCESS;
}

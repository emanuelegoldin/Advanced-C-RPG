#include <iostream>
#include <stdexcept>

#include <toml++/toml.h>

#include "Game.h"

// value set in cmake - if not we take the current directory
#ifndef RESOURCE_PATH_PREFIX
#define RESOURCE_PATH_PREFIX "."
#endif

static const std::filesystem::path resource_path{ RESOURCE_PATH_PREFIX };
static const std::filesystem::path default_config_path{
    resource_path / std::filesystem::path("config") / "config.toml"
};

int main(int argc, char** argv) try {
    std::string config_file = (argc != 2) ? default_config_path.string() : argv[1];

    if (argc != 2) {
        std::cout << "Using default root config file - use the first command line argument to "
                     "override the default"
                  << std::endl;
    }

    std::cout << "Using root config file from '" << config_file << "'" << std::endl;
    Game game(config_file);
    game.run();

    return EXIT_SUCCESS;
} catch (const toml::parse_error& config_exception) {
    std::cerr << "Application failure: Failed to parse necessary configuration file" << std::endl;
    std::cerr << config_exception << std::endl;
    return EXIT_FAILURE;
} catch (const std::exception& ex) {
    std::cerr << "Application failure: " << ex.what() << std::endl;
    return EXIT_FAILURE;
}

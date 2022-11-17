#define CATCH_CONFIG_MAIN

#include <array>

#include <SFML/Graphics.hpp>

#include <catch2/catch_test_macros.hpp>

#include "Button.h"

TEST_CASE("Button: Create", "[Button]") {
    sf::Color white{ 255, 255, 255 };
    Button button({ 0, 0 }, { 100, 100 }, "test", sf::Font(), white, white, white);
    button.update({ 1.0, 1.0 });
}

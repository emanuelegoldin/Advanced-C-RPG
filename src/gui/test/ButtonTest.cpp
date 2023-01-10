#define CATCH_CONFIG_MAIN

#include <array>

#include <SFML/Graphics.hpp>

#include <catch2/catch_test_macros.hpp>

#include "Button.h"
#include "ResourcePath.h"

TEST_CASE("Button: Create", "[Button]") {
    sf::Font test_font;
    sf::Color white{ 255, 255, 255 };
    REQUIRE(test_font.loadFromFile(ResourcePath("fonts/alagard.ttf").path().string()));
    Button button({ 0, 0 }, { 100, 100 }, "test", test_font, white, white, white);
    button.update({ 1.0, 1.0 }, { 1, 1 });
}

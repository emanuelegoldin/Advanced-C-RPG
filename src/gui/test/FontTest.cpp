#define CATCH_CONFIG_MAIN

#include <SFML/Graphics.hpp>

#include <catch2/catch_test_macros.hpp>

#include <Font.h>

TEST_CASE("Font: Load alagard.ttf font", "[Font]") {
    Font font("fonts/alagard.ttf");
}

TEST_CASE("Font: Loading invalid font throws", "[Font]") {
    REQUIRE_THROWS(Font("fonts/nonExistentInvalidFont.ttf"));
}

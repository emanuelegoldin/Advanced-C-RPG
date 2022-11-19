#define CATCH_CONFIG_MAIN

#include <SFML/Graphics.hpp>

#include <catch2/catch_test_macros.hpp>

#include <Player.h>


TEST_CASE("Player: Initialization uses valid defaults", "[Player]") {
    Player player;

    REQUIRE_FALSE(player.moveDown);
    REQUIRE_FALSE(player.moveUp);
    REQUIRE_FALSE(player.moveLeft);
    REQUIRE_FALSE(player.moveRight);

    REQUIRE(player.getSprite().getTexture() != nullptr);
    REQUIRE(player.getPosition() == sf::Vector2f{0.0f, 0.0f});
    REQUIRE(player.rotation() == 0);
}

TEST_CASE("Player: Move changes getPosition", "[Player]") {
    Player player;

    const sf::Vector2f start_position(0.0f, 0.0f);
    REQUIRE(player.getPosition() == start_position);

    player.moveRight = true;
    player.moveDown = true;
    player.updateVelocity(10.0f);

    player.move(1.0f);

    const sf::Vector2f expected_position(707.1f, 707.1f);
    std::cout << player.getPosition().x << " " << player.getPosition().y << std::endl;
    REQUIRE(std::abs(player.getPosition().x - expected_position.x) < 0.01f);
    REQUIRE(std::abs(player.getPosition().y - expected_position.y) < 0.01f);
}

TEST_CASE("Player: updateVelocity changes the velocity", "[Player]") {
    Player player;
    player.getMovementSpeed() = 1.0f;

    REQUIRE(player.getVelocity() == sf::Vector2f{0.0f, 0.0f});

    player.moveUp = true;
    player.updateVelocity(1.0f);
    REQUIRE(player.getVelocity() == sf::Vector2f{0.0f, -1.0f});
    player.moveUp = false;

    player.moveDown = true;
    player.updateVelocity(1.0f);
    REQUIRE(player.getVelocity() == sf::Vector2f{0.0f, 1.0f});
    player.moveDown = false;

    player.moveLeft = true;
    player.updateVelocity(1.0f);
    REQUIRE(player.getVelocity() == sf::Vector2f{-1.0f, 0.0f});
    player.moveLeft = false;

    player.moveRight = true;
    player.updateVelocity(1.0f);
    REQUIRE(player.getVelocity() == sf::Vector2f{1.0f, 0.0f});
    player.moveRight = false;
}

TEST_CASE("Player: Velocity stays 0 when moving in opposite directions", "[Player]") {
    Player player;
    player.getMovementSpeed() = 1.0f;

    REQUIRE(player.getPosition() == sf::Vector2f{0.0f, 0.0f});

    player.moveUp = player.moveDown = true;
    player.updateVelocity(1.0f);
    REQUIRE(player.getPosition() == sf::Vector2f{0.0f, 0.0f});
    player.moveUp = player.moveDown = false;

    player.moveLeft = player.moveRight = true;
    player.updateVelocity(1.0f);
    REQUIRE(player.getPosition() == sf::Vector2f{0.0f, 0.0f});
    player.moveLeft = player.moveRight = false;
}

TEST_CASE("Player: updateVelocity changes the velocity correctly for diagonal movement", "[Player]") {
    Player player;
    player.getMovementSpeed() = 10.0f;

    player.moveUp = player.moveRight = true;
    player.updateVelocity(1.0f);
    std::cout << player.getVelocity().x << std::endl;
    REQUIRE(std::abs(player.getVelocity().x - 7.071f) < 0.001f);
    REQUIRE(std::abs(player.getVelocity().y + 7.071f) < 0.001f);
    player.moveUp = player.moveRight = false;

    player.moveDown = player.moveRight = true;
    player.updateVelocity(1.0f);
    REQUIRE(std::abs(player.getVelocity().x - 7.071f) < 0.001f);
    REQUIRE(std::abs(player.getVelocity().y - 7.071f) < 0.001f);
    player.moveDown = player.moveRight = false;

    player.moveDown = player.moveLeft = true;
    player.updateVelocity(1.0f);
    REQUIRE(std::abs(player.getVelocity().x + 7.071f) < 0.001f);
    REQUIRE(std::abs(player.getVelocity().y - 7.071f) < 0.001f);
    player.moveDown = player.moveLeft = false;

    player.moveUp = player.moveLeft = true;
    player.updateVelocity(1.0f);
    REQUIRE(std::abs(player.getVelocity().x + 7.071f) < 0.001f);
    REQUIRE(std::abs(player.getVelocity().y + 7.071f) < 0.001f);
    player.moveUp = player.moveLeft = false;
}

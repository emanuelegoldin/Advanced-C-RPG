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

    REQUIRE(player.getSprite().getTexture() == nullptr);
    REQUIRE(player.getPosition() == sf::Vector2f{ 0.0f, 0.0f });
    REQUIRE(player.rotation() == 0);
}

TEST_CASE("Player: Move changes getPosition", "[Player]") {
    Player player;

    const sf::Vector2f start_position(0.0f, 0.0f);
    REQUIRE(player.getPosition() == start_position);

    player.move(1.0f, -1.0f, sf::seconds(10.0f));

    const sf::Vector2f expected_position(1.0f * player.getMovementSpeed() * 10.0f,
                                         -1.0f * player.getMovementSpeed() * 10.0f);
    REQUIRE(player.getPosition() == expected_position);
}

TEST_CASE("Player: updateMovement changes the getPosition", "[Player]") {
    Player player;
    player.getMovementSpeed() = 1.0f;

    const sf::Vector2f start_position(0.0f, 0.0f);
    REQUIRE(player.getPosition() == start_position);

    player.moveUp = true;
    player.updateMovement(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ 0.0f, -1.0f });
    player.moveUp = false;

    player.moveDown = true;
    player.updateMovement(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ 0.0f, 0.0f });
    player.moveDown = false;

    player.moveLeft = true;
    player.updateMovement(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ -1.0f, 0.0f });
    player.moveLeft = false;

    player.moveRight = true;
    player.updateMovement(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ 0.0f, 0.0f });
    player.moveRight = false;
}

TEST_CASE("Player: Movement in opposite directions", "[Player]") {
    Player player;
    player.getMovementSpeed() = 1.0f;

    const sf::Vector2f start_position(0.0f, 0.0f);
    REQUIRE(player.getPosition() == start_position);

    player.moveUp = player.moveDown = true;
    player.updateMovement(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == start_position);
    player.moveUp = player.moveDown = false;

    player.moveLeft = player.moveRight = true;
    player.updateMovement(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == start_position);
    player.moveLeft = player.moveRight = false;
}

TEST_CASE("Player: Movement in diagonal directions", "[Player]") {
    Player player;
    player.getMovementSpeed() = 1.0f;

    const sf::Vector2f start_position(0.0f, 0.0f);
    REQUIRE(player.getPosition() == start_position);

    player.moveUp = player.moveRight = true;
    player.updateMovement(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ 1.0f, -1.0f });
    player.moveUp = player.moveRight = false;

    player.moveDown = player.moveLeft = true;
    player.updateMovement(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == start_position);
    player.moveDown = player.moveLeft = false;

    player.moveDown = player.moveRight = true;
    player.updateMovement(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ 1.0f, 1.0f });
    player.moveDown = player.moveRight = false;

    player.moveUp = player.moveLeft = true;
    player.updateMovement(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == start_position);
    player.moveUp = player.moveLeft = false;
}

#define CATCH_CONFIG_MAIN

#include <SFML/Graphics.hpp>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "GameConfig.h"
#include "MusicService.h"
#include "ResourcePath.h"
#include <Player.h>
#include <iostream>

TEST_CASE("Player: Initialization uses valid defaults", "[Player]") {
    const ResourcePath sample_config_path{ "config/config.toml" };
    const config::GameConfig config(sample_config_path.path());
    ResourceLoader loader{ config.rootPath() };
    SfxService sfxService(config.rootPath(), config.audioConfig("sfx"));
    Player player(config.entityConfig("player"), loader, sfxService);
    player.setPosition(0.f, 0.f);

    REQUIRE_FALSE(player.moveDown);
    REQUIRE_FALSE(player.moveUp);
    REQUIRE_FALSE(player.moveLeft);
    REQUIRE_FALSE(player.moveRight);

    REQUIRE(player.getSprite().getTexture() != nullptr);
    REQUIRE(player.getPosition() == sf::Vector2f{ 0.0f, 0.0f });
    REQUIRE(player.rotation() == 0);
}

TEST_CASE("Player: Move changes getPosition", "[Player]") {
    const ResourcePath sample_config_path{ "config/config.toml" };
    const config::GameConfig config(sample_config_path.path());
    ResourceLoader loader{ config.rootPath() };
    SfxService sfxService(config.rootPath(), config.audioConfig("sfx"));
    Player player(config.entityConfig("player"), loader, sfxService);
    player.setPosition(0.f, 0.f);

    const sf::Vector2f start_position(0.0f, 0.0f);
    const float expected_movement_speed = 100.0f;

    player.setMovementSpeed(expected_movement_speed);
    REQUIRE(player.getPosition() == start_position);
    REQUIRE(player.getMovementSpeed() == Catch::Approx(expected_movement_speed));

    player.moveRight = true;
    player.moveDown = true;

    player.move(sf::seconds(10.0f));

    const sf::Vector2f expected_position(707.1f, 707.1f);
    REQUIRE(player.getPosition().x == Catch::Approx(expected_position.x));
    REQUIRE(player.getPosition().y == Catch::Approx(expected_position.y));
}

TEST_CASE("Player: update changes the velocity", "[Player]") {
    const ResourcePath sample_config_path{ "config/config.toml" };
    const config::GameConfig config(sample_config_path.path());
    ResourceLoader loader{ config.rootPath() };
    SfxService sfxService(config.rootPath(), config.audioConfig("sfx"));
    Player player(config.entityConfig("player"), loader, sfxService);
    player.setMovementSpeed(1.0f);
    player.setPosition(0.f, 0.f);

    REQUIRE(player.getPosition() == sf::Vector2f{ 0.0f, 0.0f });

    player.moveUp = true;
    player.update(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ 0.0f, -1.0f });
    player.setPosition(0.f, 0.f);
    player.moveUp = false;

    player.moveDown = true;
    player.update(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ 0.0f, 1.0f });
    player.setPosition(0.f, 0.f);
    player.moveDown = false;

    player.moveLeft = true;
    player.update(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ -1.0f, 0.0f });
    player.setPosition(0.f, 0.f);
    player.moveLeft = false;

    player.moveRight = true;
    player.update(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ 1.0f, 0.0f });
    player.setPosition(0.f, 0.f);
    player.moveRight = false;
}

TEST_CASE("Player: Velocity stays 0 when moving in opposite directions", "[Player]") {
    const ResourcePath sample_config_path{ "config/config.toml" };
    const config::GameConfig config(sample_config_path.path());
    ResourceLoader loader{ config.rootPath() };
    SfxService sfxService(config.rootPath(), config.audioConfig("sfx"));
    Player player(config.entityConfig("player"), loader, sfxService);
    player.setMovementSpeed(1.0f);
    player.setPosition(0.f, 0.f);

    REQUIRE(player.getPosition() == sf::Vector2f{ 0.0f, 0.0f });

    player.moveUp = player.moveDown = true;
    player.update(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ 0.0f, 0.0f });
    player.setPosition(0.f, 0.f);
    player.moveUp = player.moveDown = false;

    player.moveLeft = player.moveRight = true;
    player.update(sf::seconds(1.0f));
    REQUIRE(player.getPosition() == sf::Vector2f{ 0.0f, 0.0f });
    player.setPosition(0.f, 0.f);
    player.moveLeft = player.moveRight = false;
}

TEST_CASE("Player: updateVelocity changes the velocity correctly for diagonal movement",
          "[Player]") {
    const ResourcePath sample_config_path{ "config/config.toml" };
    const config::GameConfig config(sample_config_path.path());
    ResourceLoader loader{ config.rootPath() };
    SfxService sfxService(config.rootPath(), config.audioConfig("sfx"));
    Player player(config.entityConfig("player"), loader, sfxService);
    player.setMovementSpeed(10.0f);
    player.setPosition(0.f, 0.f);

    player.moveUp = player.moveRight = true;
    player.update(sf::seconds(1.0f));
    REQUIRE(std::abs(player.getPosition().x - 7.071f) < 0.001f);
    REQUIRE(std::abs(player.getPosition().y + 7.071f) < 0.001f);
    player.setPosition(0.f, 0.f);
    player.moveUp = player.moveRight = false;

    player.moveDown = player.moveRight = true;
    player.update(sf::seconds(1.0f));
    REQUIRE(std::abs(player.getPosition().x - 7.071f) < 0.001f);
    REQUIRE(std::abs(player.getPosition().y - 7.071f) < 0.001f);
    player.setPosition(0.f, 0.f);
    player.moveDown = player.moveRight = false;

    player.moveDown = player.moveLeft = true;
    player.update(sf::seconds(1.0f));
    REQUIRE(std::abs(player.getPosition().x + 7.071f) < 0.001f);
    REQUIRE(std::abs(player.getPosition().y - 7.071f) < 0.001f);
    player.setPosition(0.f, 0.f);
    player.moveDown = player.moveLeft = false;

    player.moveUp = player.moveLeft = true;
    player.update(sf::seconds(1.0f));
    REQUIRE(std::abs(player.getPosition().x + 7.071f) < 0.001f);
    REQUIRE(std::abs(player.getPosition().y + 7.071f) < 0.001f);
    player.setPosition(0.f, 0.f);
    player.moveUp = player.moveLeft = false;
}

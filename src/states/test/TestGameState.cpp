#define CATCH_CONFIG_MAIN

#include <array>

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <catch2/catch_test_macros.hpp>

#include "SfmlEventGenerator.h"

#include <GameConfig.h>
#include <GameState.h>
#include <ResourceLoader.h>
#include <ResourcePath.h>
#include <State.h>

TEST_CASE("GameState: Pause/Resume game", "[GameState]") {
    sf::RenderWindow dummy{};
    const ResourcePath sample_config_path{ "config/config.toml" };
    const config::GameConfig config(sample_config_path.path());
    ResourceLoader loader{ config.rootPath() };
    MusicService musicService(config.rootPath(), config.audioConfig("music"));
    SfxService sfxService(config.rootPath(), config.audioConfig("sfx"));
    const StateResources state_config{ .musicService = musicService,
                                       .sfxService = sfxService,
                                       .window = dummy,
                                       .config = config,
                                       .loader = loader };
    GameState state(state_config);

    REQUIRE_FALSE(state.paused());

    state.pause();
    REQUIRE(state.paused());

    state.pause();
    REQUIRE(state.paused());

    state.resume();
    REQUIRE_FALSE(state.paused());

    state.resume();
    REQUIRE_FALSE(state.paused());
}

TEST_CASE("GameState: Pause/Resume via ESC", "[GameState]") {
    sf::RenderWindow dummy{};
    const ResourcePath sample_config_path{ "config/config.toml" };
    const config::GameConfig config(sample_config_path.path());
    ResourceLoader loader{ config.rootPath() };
    MusicService musicService(config.rootPath(), config.audioConfig("music"));
    SfxService sfxService(config.rootPath(), config.audioConfig("sfx"));
    const StateResources state_config{ .musicService = musicService,
                                       .sfxService = sfxService,
                                       .window = dummy,
                                       .config = config,
                                       .loader = loader };
    GameState state(state_config);

    const sf::Event esc_press = EventGenerator::generateKeyPressedEvent(sf::Keyboard::Key::Escape);

    REQUIRE_FALSE(state.paused());

    state.handleEvent(esc_press, sf::Time());
    REQUIRE(state.paused());

    state.handleEvent(esc_press, sf::Time());
    REQUIRE_FALSE(state.paused());
}

TEST_CASE("GameState: WASD causes player movement", "[GameState]") {
    sf::RenderWindow dummy{};
    const ResourcePath sample_config_path{ "config/config.toml" };
    const config::GameConfig config(sample_config_path.path());
    ResourceLoader loader{ config.rootPath() };
    MusicService musicService(config.rootPath(), config.audioConfig("music"));
    SfxService sfxService(config.rootPath(), config.audioConfig("sfx"));
    const StateResources state_config{ .musicService = musicService,
                                       .sfxService = sfxService,
                                       .window = dummy,
                                       .config = config,
                                       .loader = loader };
    GameState state(state_config);

    const sf::Event w_press = EventGenerator::generateKeyPressedEvent(sf::Keyboard::Key::W);
    const sf::Event a_press = EventGenerator::generateKeyPressedEvent(sf::Keyboard::Key::A);
    const sf::Event s_press = EventGenerator::generateKeyPressedEvent(sf::Keyboard::Key::S);
    const sf::Event d_press = EventGenerator::generateKeyPressedEvent(sf::Keyboard::Key::D);

    const sf::Event w_release = EventGenerator::generateKeyReleasedEvent(sf::Keyboard::Key::W);
    const sf::Event a_release = EventGenerator::generateKeyReleasedEvent(sf::Keyboard::Key::A);
    const sf::Event s_release = EventGenerator::generateKeyReleasedEvent(sf::Keyboard::Key::S);
    const sf::Event d_release = EventGenerator::generateKeyReleasedEvent(sf::Keyboard::Key::D);

    REQUIRE_FALSE(state.getPlayer().moveDown);
    REQUIRE_FALSE(state.getPlayer().moveUp);
    REQUIRE_FALSE(state.getPlayer().moveLeft);
    REQUIRE_FALSE(state.getPlayer().moveRight);

    const std::array<sf::Event, 4> presses{ w_press, a_press, s_press, d_press };
    const std::array<sf::Event, 4> releases{ w_release, a_release, s_release, d_release };
    const std::array<const bool*, 4> player_movement{ &state.getPlayer().moveUp,
                                                      &state.getPlayer().moveLeft,
                                                      &state.getPlayer().moveDown,
                                                      &state.getPlayer().moveRight };

    for (size_t key_index = 0; key_index < presses.size(); ++key_index) {
        // Send key press - e.g. start player movement
        CAPTURE(key_index);
        state.handleEvent(presses[key_index], sf::Time());

        for (size_t i = 0; i < player_movement.size(); ++i) {
            CAPTURE(i);
            if (key_index == i) {
                REQUIRE(*player_movement[i]);
            } else {
                REQUIRE_FALSE(*player_movement[i]);
            }
        }

        // Send key release - e.g. stop player moevement
        state.handleEvent(releases[key_index], sf::Time());
        for (size_t i = 0; i < player_movement.size(); ++i) {
            REQUIRE_FALSE(*player_movement[i]);
        }
    }
}

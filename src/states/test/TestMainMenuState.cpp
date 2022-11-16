#define CATCH_CONFIG_MAIN

#include <string>
#include <string_view>

#include <SFML/Graphics.hpp>

#include <catch2/catch_test_macros.hpp>

#include "SfmlEventGenerator.h"

#include <GameConfig.h>
#include <MainMenuState.h>
#include <ResourcePath.h>
#include <State.h>

TEST_CASE("MainMenuState: Pause/Resume game", "[MainMenuState]") {
    sf::RenderWindow dummy{};
    std::stack<std::unique_ptr<State>> dummyStack{};
    const ResourcePath sample_config_path{ "config/config.toml" };
    const config::GameConfig config(sample_config_path.path());
    MainMenuState state(dummy, dummyStack, config);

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

TEST_CASE("MainMenuState: Pause/Resume via ESC", "[MainMenuState]") {
    sf::RenderWindow dummy{};
    std::stack<std::unique_ptr<State>> dummyStack{};
    const ResourcePath sample_config_path{ "config/config.toml" };
    const config::GameConfig config(sample_config_path.path());
    MainMenuState state(dummy, dummyStack, config);

    const sf::Event esc_press = EventGenerator::generateKeyPressedEvent(sf::Keyboard::Key::Escape);

    REQUIRE_FALSE(state.paused());

    state.handleEvent(esc_press, 0.0);
    REQUIRE(state.paused());

    state.handleEvent(esc_press, 0.0);
    REQUIRE_FALSE(state.paused());
}

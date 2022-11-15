#define CATCH_CONFIG_MAIN

#include <SFML/Graphics.hpp>

#include <catch2/catch_test_macros.hpp>

#include "SfmlEventGenerator.hpp"

#include <State.h>
#include <MainMenuState.h>

TEST_CASE("MainMenuState: Pause/Resume game", "[MainMenuState]") {
    sf::RenderWindow dummy{};
    std::stack<std::unique_ptr<State>> dummyStack{};
    MainMenuState state(dummy, dummyStack);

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
    MainMenuState state{dummy, dummyStack};

    const sf::Event esc_press = EventGenerator::generateKeyPressedEvent(sf::Keyboard::Key::Escape);

    REQUIRE_FALSE(state.paused());

    state.handleEvent(esc_press, 0.0);
    REQUIRE(state.paused());

    state.handleEvent(esc_press, 0.0);
    REQUIRE_FALSE(state.paused());
}

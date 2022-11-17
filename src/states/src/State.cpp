#include "State.h"

State::State(const StateConfig& config) : state_config(config), isPaused(false) {}

State::~State() {}

bool State::paused() const {
    return isPaused;
}

sf::RenderWindow& State::window() {
    return state_config.window;
}

void State::updateMousePositions(std::optional<std::reference_wrapper<sf::View>> viewOptional) {
    auto& window{ this->window() };
    mousePosScreen = sf::Mouse::getPosition();
    mousePosWindow = sf::Mouse::getPosition(window);

    if (viewOptional.has_value()) {
        window.setView(viewOptional.value());
    }

    mousePosView = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    window.setView(window.getDefaultView());
}

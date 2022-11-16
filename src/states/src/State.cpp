#include "State.h"

State::State(sf::RenderWindow& window, statesStackRef statesVector)
    : window(window), statesStack(statesVector), isPaused(false) {}

State::~State() {}

bool State::paused() const {
    return isPaused;
}

void State::updateMousePositions(std::optional<std::reference_wrapper<sf::View>> viewOptional) {
    mousePosScreen = sf::Mouse::getPosition();
    mousePosWindow = sf::Mouse::getPosition(window);

    if (viewOptional.has_value()) {
        window.setView(viewOptional.value());
    }

    mousePosView = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    window.setView(window.getDefaultView());
}

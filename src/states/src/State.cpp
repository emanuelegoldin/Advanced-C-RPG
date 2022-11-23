#include "State.h"

State::State(sf::RenderWindow& window) : window(window), status(StateStatus::Running) {}

State::~State() {}

bool State::paused() const {
    return this->status == StateStatus::Paused;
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

StateStatus State::getStatus() {
    return this->status;
}

void State::setStatus(StateStatus newStatus) {
    this->status = newStatus;
}

void State::pushNewState(StateType newState) {
    this->nextState = newState;
    this->status = StateStatus::AddState;
}

StateType State::getNextState() {
    return this->nextState;
}

#include "State.h"

State::State(const StateConfig& config) : state_config(config), status(StateStatus::Running) {}

State::~State() {}

bool State::paused() const {
    return this->status == StateStatus::Paused;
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

StateStatus State::getStatus() {
    return this->status;
}

void State::addState(std::unique_ptr<State> newState) {
    this->nextState = std::move(newState);
    this->status = StateStatus::AddState;
}

std::unique_ptr<State> State::getNextState() {
    return std::move(this->nextState);
}

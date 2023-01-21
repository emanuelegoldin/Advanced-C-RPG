#include "State.h"

State::State(const StateResources& resources)
    : resources(resources), status(StateStatus::Running) {
}

State::~State() {}

bool State::paused() const {
    return this->status == StateStatus::Paused;
}

sf::RenderWindow& State::window() {
    return resources.window;
}

const config::GameConfig& State::gameConfig() const {
    return resources.config;
}

const config::Config& State::stateConfig(const std::string& state_name) const {
    return resources.config.stateConfig(state_name);
}

const config::Config& State::entityConfig(const std::string& entity_name) const {
    return resources.config.entityConfig(entity_name);
}

const config::Config& State::mapConfig(const std::string& map_name) const {
    return resources.config.mapConfig(map_name);
}

const config::Config& State::itemConfig(const std::string& items) const {
    return resources.config.itemConfig(items);
}

const config::Config& State::audioConfig(const std::string& audio_name) const {
    return resources.config.audioConfig(audio_name);
}

const config::Config& State::guiConfig(const std::string& gui) const {
    return resources.config.guiConfig(gui);
}

const ResourceLoader& State::loader() const {
    return resources.loader;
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

void State::setStatus(StateStatus newStatus) {
    this->status = newStatus;
}

std::unique_ptr<State> State::getNextState() {
    return std::move(this->nextState);
}

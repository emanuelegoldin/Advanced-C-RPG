#include "State.h"

State::State(const StateConfig& config, const AudioServices& audioServices)
    : state_config(config), status(StateStatus::Running), audioServices(audioServices) {
}

State::~State() {}

bool State::paused() const {
    return this->status == StateStatus::Paused;
}

sf::RenderWindow& State::window() {
    return state_config.window;
}

const config::GameConfig& State::gameConfig() const {
    return state_config.config;
}

const config::Config& State::stateConfig(const std::string& state_name) const {
    return state_config.config.stateConfig(state_name);
}

const config::Config& State::entityConfig(const std::string& entity_name) const {
    return state_config.config.entityConfig(entity_name);
}

const config::Config& State::mapConfig(const std::string& map_name) const {
    return state_config.config.mapConfig(map_name);
}

const config::Config& State::itemConfig(const std::string& items) const {
    return state_config.config.itemConfig(items);
}

const config::Config& State::musicConfig(const std::string& music_name) const {
    return state_config.config.audioConfig(music_name);
}

const config::Config& State::guiConfig(const std::string& gui) const {
    return state_config.config.guiConfig(gui);
}

const ResourceLoader& State::loader() const {
    return state_config.loader;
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

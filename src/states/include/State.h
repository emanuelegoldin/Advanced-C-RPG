#pragma once

#include <optional>

// SFML includes
#include <SFML/Graphics.hpp>
#include <memory>

#include "Config.h"
#include "GameConfig.h"
#include "ResourceLoader.h"

#include "AudioServices.h"
#include "MusicService.h"
#include "StateStatusEnum.h"

struct StateConfig {
    sf::RenderWindow& window;
    const config::GameConfig& config;
    const ResourceLoader& loader;
};

class State {
  protected:
    StateConfig state_config;
    StateStatus status;
    std::unique_ptr<State> nextState;
    AudioServices audioServices;

    sf::Vector2i mousePosScreen;
    sf::Vector2i mousePosWindow;
    sf::Vector2f mousePosView;

  public:
    explicit State(const StateConfig& config, const AudioServices& audioServices);
    virtual ~State();

    virtual void pause() = 0;
    virtual void resume() = 0;
    virtual void update(sf::Time dTime) = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual void handleEvent(const sf::Event& event, sf::Time dTime) = 0;

    virtual StateStatus getStatus();
    virtual void setStatus(StateStatus newStatus);
    virtual std::unique_ptr<State> getNextState();
    virtual void updateMousePositions(std::optional<std::reference_wrapper<sf::View>> viewOptional);
    virtual bool paused() const;

    sf::RenderWindow& window();
    const config::GameConfig& gameConfig() const;
    const config::Config& stateConfig(const std::string& state_name) const;
    const config::Config& entityConfig(const std::string& entity_name) const;
    const config::Config& mapConfig(const std::string& map_name) const;
    const config::Config& itemConfig(const std::string& items) const;
    const config::Config& musicConfig(const std::string& music_name) const;
    const config::Config& guiConfig(const std::string& gui) const;
    const ResourceLoader& loader() const;
};
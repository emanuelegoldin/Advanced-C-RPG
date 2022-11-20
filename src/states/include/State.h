#ifndef STATE_H
#define STATE_H

#include <optional>

// SFML includes
#include <SFML/Graphics.hpp>
#include <memory>

#include "GameConfig.h"
#include "ResourceLoader.h"
#include "StateStatus.h"

struct StateConfig {
    sf::RenderWindow& window;
    const config::GameConfig& config;
    ResourceLoader& loader;
};

class State {
  protected:
    StateConfig state_config;
    StateStatus status;
    std::unique_ptr<State> nextState;

    sf::Vector2i mousePosScreen;
    sf::Vector2i mousePosWindow;
    sf::Vector2f mousePosView;

  public:
    explicit State(const StateConfig& config);
    virtual ~State();

    virtual void pause() = 0;
    virtual void resume() = 0;
    virtual void update(const float& dTime) = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual void handleEvent(const sf::Event& event, const float& dTime) = 0;

    virtual void addState(std::unique_ptr<State> newState);
    virtual StateStatus getStatus();
    virtual std::unique_ptr<State> getNextState();
    virtual void updateMousePositions(std::optional<std::reference_wrapper<sf::View>> viewOptional);

    bool paused() const;
    sf::RenderWindow& window();
};

#endif
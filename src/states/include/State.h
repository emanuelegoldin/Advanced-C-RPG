#ifndef STATE_H
#define STATE_H

#include <optional>

// SFML includes
#include <SFML/Graphics.hpp>
#include <memory>
#include <stack>

#include "GameConfig.h"
#include "ResourceLoader.h"
#include "StateStatus.h"

struct StateConfig {
    sf::RenderWindow& window;
    const config::GameConfig& config;
    ResourceLoader& loader;
};

class State {
  private:
  protected:
    StateConfig state_config;
    bool isPaused = false;

    sf::Vector2i mousePosScreen;
    sf::Vector2i mousePosWindow;
    sf::Vector2f mousePosView;

  public:
    State(const StateConfig& config);
    virtual ~State();

    virtual void pause() = 0;
    virtual void resume() = 0;
    virtual void update(const float& dTime) = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual void handleEvent(const sf::Event& event, const float& dTime) = 0;

    virtual StateStatus status() const = 0;
    virtual std::unique_ptr<State> nextState() const = 0;

    sf::RenderWindow& window();
    bool paused() const;

    virtual void updateMousePositions(std::optional<std::reference_wrapper<sf::View>> viewOptional);
};

#endif
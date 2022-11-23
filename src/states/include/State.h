#ifndef STATE_H
#define STATE_H

#include <optional>

// SFML includes
#include <SFML/Graphics.hpp>
#include <memory>
#include <stack>


#include "StateStatusEnum.h"
#include "StateTypeEnum.h"

class State {
  private:
  protected:
    using statesStackRef = std::stack<std::unique_ptr<State>>&;
    sf::RenderWindow& window;
    StateStatus status;
    StateType nextState;

    sf::Vector2i mousePosScreen;
    sf::Vector2i mousePosWindow;
    sf::Vector2f mousePosView;

  public:
    explicit State(sf::RenderWindow& window);
    virtual ~State();

    virtual void pause() = 0;
    virtual void resume() = 0;
    virtual void update(sf::Time dTime) = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual void handleEvent(const sf::Event& event, sf::Time dTime) = 0;

    virtual void pushNewState(StateType newState);
    virtual StateStatus getStatus();
    virtual void setStatus(StateStatus newStatus);
    virtual StateType getNextState();
    virtual void updateMousePositions(std::optional<std::reference_wrapper<sf::View>> viewOptional);
    virtual bool paused() const;
};

#endif
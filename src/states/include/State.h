#ifndef STATE_H
#define STATE_H

#include <optional>

// SFML includes
#include <SFML/Graphics.hpp>
#include <stack>
#include <memory>

#include "StateStatus.h"

class State
{
private:

protected:
	using statesStackRef = std::stack<std::unique_ptr<State>>&;
	sf::RenderWindow& window;
    StateStatus status;
    std::unique_ptr<State> nextState;

    sf::Vector2i mousePosScreen;
	sf::Vector2i mousePosWindow;
	sf::Vector2f mousePosView;

public:
	explicit State(sf::RenderWindow& window);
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

    virtual bool paused() const;
};

#endif
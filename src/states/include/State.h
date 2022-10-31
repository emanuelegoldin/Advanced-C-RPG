#ifndef STATE_H
#define STATE_H

// SFML includes
#include <SFML/Graphics.hpp>
#include <stack>
#include <memory>

class State
{
private:

protected:
	sf::RenderWindow& window;
    std::stack<std::unique_ptr<State>>& stateStack;
	bool isPaused = false;

	sf::Vector2i mousePosScreen;
	sf::Vector2i mousePosWindow;
	sf::Vector2f mousePosView;

public:
	State(sf::RenderWindow& window, std::stack<std::unique_ptr<State>>& stateStack);
	virtual ~State();

	virtual void pause() = 0;
	virtual void resume() = 0;
	virtual void update(const float& dTime) = 0;
	virtual void render(sf::RenderTarget& target) = 0;
	virtual void handleEvent(const sf::Event& event, const float& dTime) = 0;

	virtual void updateMousePositions();
};

#endif
#ifndef STATE_H
#define STATE_H

#include <optional>

// SFML includes
#include <SFML/Graphics.hpp>

class State
{
private:

protected:
	sf::RenderWindow& window;
	bool isPaused = false;

	sf::Vector2i mousePosScreen;
	sf::Vector2i mousePosWindow;
	sf::Vector2f mousePosView;

public:
	State(sf::RenderWindow& window);
	virtual ~State();

	virtual void pause() = 0;
	virtual void resume() = 0;
	virtual void update(const float& dTime) = 0;
	virtual void render(sf::RenderTarget& target) = 0;
	virtual void handleEvent(const sf::Event& event, const float& dTime) = 0;

	bool paused() const;

	virtual void updateMousePositions(std::optional<std::reference_wrapper<sf::View>> viewOptional);
};

#endif
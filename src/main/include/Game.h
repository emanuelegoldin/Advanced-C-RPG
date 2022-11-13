#ifndef GAME_H
#define GAME_H

#include <memory>

#include "CombatState.h"
#include "GameState.h"
#include "CombatMenuState.h"

class Game
{

private:
	Player player;

	std::unique_ptr<sf::RenderWindow> window;
	sf::Event sfmlEvent;

	sf::Clock dTimeClock;
	float dTime;

	std::unique_ptr<std::stack<std::unique_ptr<State>>> statesStack;

	void initWindow();
	void initStates();

public:
	Game();
	~Game();

	void run();
	void update();
	void updateSFMLEvents();
	void updateDTime();
	void render();
};

#endif
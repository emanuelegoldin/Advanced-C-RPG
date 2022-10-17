#ifndef GAME_H
#define GAME_H

#include "MainMenuState.h"

class Game
{

private:

	sf::RenderWindow* window;
	sf::Event sfmlEvent;

	sf::Clock dTimeClock;
	float dTime;

	std::stack<State*> stateStack;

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
#include "State.h"

State::State(sf::RenderWindow* window)
{
	this->window = window;
	this->isPaused = false;
}

State::~State()
{
}

void State::updateMousePositions()
{
	this->mousePosScreen = sf::Mouse::getPosition();
	this->mousePosWindow = sf::Mouse::getPosition(*this->window);
	this->mousePosView = this->window->mapPixelToCoords(sf::Mouse::getPosition(*this->window));
}

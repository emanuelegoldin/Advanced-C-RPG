#include "State.h"

State::State(sf::RenderWindow& window, std::stack<std::unique_ptr<State>>& stateStack) : window(window), stateStack(stateStack), isPaused(false)
{
}

State::~State()
{
}

void State::updateMousePositions()
{
	this->mousePosScreen = sf::Mouse::getPosition();
	this->mousePosWindow = sf::Mouse::getPosition(this->window);
	this->mousePosView = this->window.mapPixelToCoords(sf::Mouse::getPosition(this->window));
}

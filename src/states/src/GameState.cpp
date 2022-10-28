#include "GameState.h"

GameState::GameState(sf::RenderWindow& window)
	: State(window)
{
	window.setKeyRepeatEnabled(false);
}

GameState::~GameState()
{
}

void GameState::pause()
{
	this->isPaused = true;
	std::cout << "GameState paused!" << std::endl;
}

void GameState::resume()
{
	this->isPaused = false;
	std::cout << "GameState resumed!" << std::endl;
}

void GameState::update(const float& dTime)
{
	this->updateMousePositions();
	this->player.update(dTime);
}

void GameState::render(sf::RenderTarget& target)
{
	this->player.render(target);
}

void GameState::handleEvent(const sf::Event& event, const float& dTime)
{
	(void)dTime;
	if (event.type == sf::Event::KeyPressed)
	{
		if (event.key.code == sf::Keyboard::Escape)
		{
			if (!this->isPaused) {
				this->pause();
			} else {
				this->resume();
			}
		}
		else if (event.key.code == sf::Keyboard::A)
		{
			this->player.moveLeft = true;
		}
		else if (event.key.code == sf::Keyboard::D)
		{
			this->player.moveRight = true;
		}
		else if (event.key.code == sf::Keyboard::W)
		{
			this->player.moveUp = true;
		}
		else if (event.key.code == sf::Keyboard::S)
		{
			this->player.moveDown = true;
		}
	}

	if (event.type == sf::Event::KeyReleased)
	{
		if (event.key.code == sf::Keyboard::A)
		{
			this->player.moveLeft = false;
		}
		else if (event.key.code == sf::Keyboard::D)
		{
			this->player.moveRight = false;
		}
		else if (event.key.code == sf::Keyboard::W)
		{
			this->player.moveUp = false;
		}
		else if (event.key.code == sf::Keyboard::S)
		{
			this->player.moveDown = false;
		}
	}
}

const Player& GameState::getPlayer() const {
	return player;
}

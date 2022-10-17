#include "GameState.h"

GameState::GameState(sf::RenderWindow* window)
	: State(window)
{
	window->setKeyRepeatEnabled(false);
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

void GameState::render(sf::RenderTarget* target)
{
	this->player.render(target);
}

void GameState::handleEvent(const sf::Event& event, const float& dTime)
{
	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
	{
		if (!this->isPaused)
		{
			this->pause();
		}
		else
		{
			this->resume();
		}
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{
		this->player.move(-1.f, 0.f, dTime);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
	{
		this->player.move(1.f, 0.f, dTime);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
	{
		this->player.move(0.f, -1.f, dTime);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
	{
		this->player.move(0.f, 1.f, dTime);
	}
}

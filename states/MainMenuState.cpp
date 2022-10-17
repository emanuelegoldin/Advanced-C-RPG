#include "MainMenuState.h"

void MainMenuState::initFonts()
{
	if (!this->font.loadFromFile("fonts/alagard.ttf"))
	{
		throw("ERROR::MAINMENUSTATE::COULD NOT LOAD FONT");
	}
}

MainMenuState::MainMenuState(sf::RenderWindow* window)
	: State(window)
{
	this->initFonts();

	this->startButton = new Button(sf::Vector2f(100.f, 100.f), sf::Vector2f(150.f, 50.f),
		"New Game",
		&this->font,
		sf::Color(70, 70, 70, 200),
		sf::Color(150, 150, 150, 255),
		sf::Color(20, 20, 20, 200));
	this->isPaused = false;
	window->setKeyRepeatEnabled(false);
	this->background.setSize(sf::Vector2f(window->getSize()));
	this->background.setFillColor(sf::Color::Magenta);
}

MainMenuState::~MainMenuState()
{
	delete this->startButton;
}

void MainMenuState::pause()
{
	this->isPaused = true;
	this->background.setFillColor(sf::Color::Green);
	std::cout << "MainMenuState paused!" << std::endl;
}

void MainMenuState::resume()
{
	this->isPaused = false;
	this->background.setFillColor(sf::Color::Magenta);
	std::cout << "MainMenuState resumed!" << std::endl;
}

void MainMenuState::update(const float& dTime)
{
	this->updateMousePositions();
	this->startButton->update(this->mousePosView);

}

void MainMenuState::render(sf::RenderTarget* target)
{
	target->draw(this->background);
	this->startButton->render(target);
}

void MainMenuState::handleEvent(const sf::Event& event, const float& dTime)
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
}

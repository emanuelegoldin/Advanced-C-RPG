#include "MainMenuState.h"


MainMenuState::MainMenuState(sf::RenderWindow& window)
	: State(window),
	  font(MAIN_MENU_STATE_FONT),
	  startButton(sf::Vector2f(200.f, 200.f), sf::Vector2f(150.f, 50.f), "New Game",
		this->font, sf::Color(70, 70, 70, 200), sf::Color(150, 150, 150, 255),
		sf::Color(20, 20, 20, 200))
{
	window.setKeyRepeatEnabled(false);
	this->background.setSize(sf::Vector2f(window.getSize()));
	this->background.setFillColor(sf::Color::White);
}

MainMenuState::~MainMenuState()
{
}

void MainMenuState::pause()
{
	this->status = StateStatus::Paused;
	this->background.setFillColor(sf::Color::Green);
	std::cout << "MainMenuState paused!" << std::endl;
}

void MainMenuState::resume()
{
    this->status = StateStatus::Running;
	this->background.setFillColor(sf::Color::White);
	std::cout << "MainMenuState resumed!" << std::endl;
    this->addState(std::make_unique<GameState>(this->window));
}

void MainMenuState::update(const float& dTime)
{
	(void)dTime;
	updateMousePositions(std::nullopt);
    for (auto & ui_component : this->ui_components)
    {
        ui_component.second->update(this->mousePosView);
    }
}

void MainMenuState::render(sf::RenderTarget& target)
{
	target.draw(this->background);
    this->ui_components["start_button"] = &startButton;
    for (auto & ui_component : this->ui_components)
    {
        ui_component.second->render(target);
    }
}

void MainMenuState::handleEvent(const sf::Event& event, const float& dTime)
{
	(void)dTime;
	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
	{
		if (this->status != StateStatus::Paused)
		{
			this->pause();
		}
		else
		{
			this->resume();
		}
	}
}

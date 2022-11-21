#include "MainMenuState.h"


MainMenuState::MainMenuState(sf::RenderWindow& window)
	: State(window),
	  font(MAIN_MENU_STATE_FONT)
{
	window.setKeyRepeatEnabled(false);
	this->background.setSize(sf::Vector2f(window.getSize()));
	this->background.setFillColor(sf::Color::White);
    this->initButtons();
}

MainMenuState::~MainMenuState()
= default;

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
}

void MainMenuState::update(const sf::Time& dTime)
{
	(void)dTime;
	this->updateMousePositions(std::nullopt);
    this->updateButtonStates();
    this->handleButtonPress();
}

void MainMenuState::render(sf::RenderTarget& target)
{
	target.draw(this->background);
    for (auto & ui_component : this->ui_components)
    {
        ui_component.second->renderSelfAndChildren(target);
    }
}

void MainMenuState::handleEvent(const sf::Event& event, const sf::Time& dTime)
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

void MainMenuState::initButtons(){
    auto baseBtnColor = sf::Color(70, 70, 70, 200);
    auto hoverBtnColor = sf::Color(150, 150, 150, 255);
    auto activeBtnColor = sf::Color(20, 20, 20, 200);

    this->ui_components[start_button_id] = std::make_unique<Button>(sf::Vector2f(200.f, 200.f), sf::Vector2f(150.f, 50.f), "New Game",
                                                                   this->font, baseBtnColor, hoverBtnColor,activeBtnColor);
    this->ui_components[quit_button_id] = std::make_unique<Button>(sf::Vector2f(400.f, 200.f), sf::Vector2f(150.f, 50.f), "Quit",
                                                                  this->font, baseBtnColor, hoverBtnColor,activeBtnColor);
}

void MainMenuState::updateButtonStates()
{
    for (auto & ui_component : this->ui_components)
    {
        ui_component.second->update(this->mousePosView);
    }
}

void MainMenuState::handleButtonPress()
{
    auto & start_button = ui_components[start_button_id];
    auto & quit_button = ui_components[quit_button_id];
    if (start_button != nullptr && start_button->isActive())
    {
        this->pushNewState(StateType::Game);
    } else if (quit_button != nullptr && quit_button->isActive())
    {
        this->status = StateStatus::Finished;
    }
}

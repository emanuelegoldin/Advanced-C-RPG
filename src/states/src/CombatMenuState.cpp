#include "CombatMenuState.h"

CombatMenuState::CombatMenuState(sf::RenderWindow& window) 
    : State(window),
    font(BATTLE_MENU_STATE_FONT),
    menuItems(std::vector<std::string>{"Fight", "Run"},
        sf::Vector2f{window.getSize().x * 0.9f, window.getSize().y * 0.25f},
        sf::Vector2f{window.getSize().x * 0.05f,window.getSize().y * 0.75f}, this->font)
{
    window.setKeyRepeatEnabled(false);
}

CombatMenuState::~CombatMenuState(){}
void CombatMenuState::pause(){}
void CombatMenuState::resume(){}
void CombatMenuState::updateMousePositions(){}

void CombatMenuState::update(const float& dTime){
    (void)dTime;
}
void CombatMenuState::render(sf::RenderTarget& target){
    this->menuItems.render(target);
}
void CombatMenuState::handleEvent(const sf::Event& event, const float& dTime){
    (void)dTime;
    if (event.type == sf::Event::KeyPressed)
	{
	    if (event.key.code == sf::Keyboard::A)
		{
            this->moveCursorLeft();
		}
		else if (event.key.code == sf::Keyboard::D)
		{
            this->moveCursorRight();
		}
	}
}

void CombatMenuState::moveCursorLeft(){
    this->menuItems.update(sf::Vector2f{-1.0,0.0}, -1);
}

void CombatMenuState::moveCursorRight(){
    this->menuItems.update(sf::Vector2f{1.0,0.0}, 1);
}
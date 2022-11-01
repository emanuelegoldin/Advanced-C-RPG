#include "CombatMenuState.h"

CombatMenuState::CombatMenuState(sf::RenderWindow& window, std::stack<std::unique_ptr<State>>& stateStack) 
    : State(window, stateStack),
    font(BATTLE_MENU_STATE_FONT),
    menuItems({"Fight", "Run"},
        {window.getSize().x * 0.9f, window.getSize().y * 0.25f},
        {window.getSize().x * 0.05f,window.getSize().y * 0.75f},
        this->font)
{
    window.setKeyRepeatEnabled(false);
}

CombatMenuState::~CombatMenuState(){}
void CombatMenuState::updateMousePositions(){}

void CombatMenuState::update(const float& dTime){
    (void)dTime;
    this->menuItems.update();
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
            this->menuItems.moveCursorLeft();
		}
		else if (event.key.code == sf::Keyboard::D)
		{
            this->menuItems.moveCursorRight();
		}
        else if (event.key.code == sf::Keyboard::Enter)
        {
            // Execute selected item callback
        }
	}
}
#include "CombatMenuState.h"
#include "DialogState.h"

CombatMenuState::CombatMenuState(sf::RenderWindow& window, statesVectorRef statesVector) 
    : State(window, statesVector),
    font(BATTLE_MENU_STATE_FONT),
    menuItems({
        {
            {"Fight", [&]() mutable{

            }},
            {"Run", [&]() mutable {
                statesVector.push_back(std::make_unique<DialogState>(
                    window, 
                    statesVector,
                    "You f****** coward...",
                    [&]() mutable {
                        // Run dialog is on top of Overworld, BattleState, BattleMenu
                        // hence, to go back to overworld we need to call pop_back three times.
                        statesVector.pop_back();
                        statesVector.pop_back();
                        statesVector.pop_back();
                    }));
            }}
        },
        {window.getSize().x * 0.9f, window.getSize().y * 0.25f},
        {window.getSize().x * 0.05f,window.getSize().y * 0.75f},
        this->font
        })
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
            this->menuItems.onSelect();
        }
	}
}
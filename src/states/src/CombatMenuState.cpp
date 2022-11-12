#include "CombatMenuState.h"
#include "DialogState.h"

CombatMenuState::CombatMenuState(sf::RenderWindow& window, statesVectorRef statesVector) 
    : State(window, statesVector),
    font(BATTLE_MENU_STATE_FONT),
    menuItems(
        static_cast<sf::Vector2f>(window.getSize()),
        1,
        2
    )
    /* menuItems({
        {
            {"Fight", [&]() mutable{

            }},
            {"Run", [&s = statesVector, &w = window]() mutable {
                s.push_back(std::make_unique<DialogState>(
                    w, 
                    s,
                    "You f****** coward...",
                    [&s = s]() mutable {
                        // Run dialog is on top of Overworld, BattleState, BattleMenu
                        // hence, to go back to overworld we need to call pop_back three times.
                        s.pop_back();
                        s.pop_back();
                        s.pop_back();
                    }));
            }}
        },
        {window.getSize().x * 0.9f, window.getSize().y * 0.25f},
        {window.getSize().x * 0.05f,window.getSize().y * 0.75f},
        this->font
        }) */
{
    window.setKeyRepeatEnabled(false);
    sf::Text fight = {"Fight", this->font.font()};
    sf::Text run = {"Run", this->font.font()};
    fight.setFillColor(sf::Color::Black);
    this->menuItems.addItem(fight);
    this->menuItems.addItem(run);
}

CombatMenuState::~CombatMenuState(){}
void CombatMenuState::updateMousePositions(){}

void CombatMenuState::update(const float& dTime){
    (void)dTime;
    //this->menuItems.update();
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
            //this->menuItems.moveCursorLeft();
		}
		else if (event.key.code == sf::Keyboard::D)
		{
            //this->menuItems.moveCursorRight();
		}
        else if (event.key.code == sf::Keyboard::Enter)
        {
            //this->menuItems.onSelect();
        }
	}
}
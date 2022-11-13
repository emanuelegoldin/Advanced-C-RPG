#include "CombatMenuState.h"
#include "DialogState.h"

void CombatMenuState::initMenu(){
    sf::Text fight = {"Fight", this->font.font()};
    sf::Text run = {"Run", this->font.font()};
    fight.setFillColor(sf::Color::Black);
    this->menuItems.addItem(fight);
    this->menuItems.addItem(run);
}

void CombatMenuState::initCallbacksVector(std::vector<std::unique_ptr<State>>& renderingVector, battleStatusRef battleStatus){
    this->callbacks.push_back({
        [&bs = battleStatus, &s = this->statesStack, &v = renderingVector, &w = this->window]() mutable{
            bs--;
            v.push_back(std::make_unique<DialogState>(
                    w,
                    s,
                    "The enemy still has "+std::to_string(bs)+" hp",
                    [&v = v]() mutable {
                        // Run dialog is on top of Overworld, BattleState, BattleMenu
                        // hence, to go back to overworld we need to call pop_back three times.
                        v.pop_back();
                    }));
        }
    });
    this->callbacks.push_back({
        [&s = this->statesStack, &v = renderingVector, &w = this->window]() mutable {
                v.push_back(std::make_unique<DialogState>(
                    w,
                    s,
                    "You f****** coward...",
                    [&s = s]() mutable {
                        // Run dialog is on top of Overworld, BattleState, BattleMenu
                        // hence, to go back to overworld we need to call pop_back three times.
                        s.pop();
                    }));
            }
    });
}

CombatMenuState::CombatMenuState(sf::RenderWindow& window, statesStackRef statesStack, std::vector<std::unique_ptr<State>>& renderingVector, battleStatusRef battleStatus) 
    : State(window, statesStack),
    font(BATTLE_MENU_STATE_FONT),
    menuItems(
        static_cast<sf::Vector2f>(window.getSize()),
        1,
        2
    )
{
    window.setKeyRepeatEnabled(false);
    this->initMenu();
    this->initCallbacksVector(renderingVector, battleStatus);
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
            if (this->currentSelectedItem > 0){
                this->currentSelectedItem--;
                this->menuItems.moveCursorLeft();
            }
		}
		else if (event.key.code == sf::Keyboard::D)
		{
            if (this->currentSelectedItem < this->menuItems.getSize() - 1){
                this->currentSelectedItem++;
                this->menuItems.moveCursorRight();
            }
		}
        else if (event.key.code == sf::Keyboard::Enter)
        {
            std::invoke(this->callbacks.at(this->currentSelectedItem));
        }
	}
}
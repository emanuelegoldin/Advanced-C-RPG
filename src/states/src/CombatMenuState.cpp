#include "CombatMenuState.h"
#include "DialogState.h"

using enum CombatState::Status;

void CombatMenuState::initMenu(){
    this->menuItems.addItem({"Fight", this->font.font()});
    this->menuItems.addItem({"Run", this->font.font()});
}

void CombatMenuState::initCallbacksVector(rendVecRef renderingVector, hpRef hp, battleStatusRef battleStatus){
    this->callbacks.push_back({
        [
            &hp = hp,
            &battleStatus = battleStatus,
            &v = renderingVector,
            &w = this->window
        ]() mutable{
            hp--;
            v.push_back(std::make_unique<DialogState>(
                    w,
                    "The enemy still has "+std::to_string(hp)+" hp",
                    [&battleStatus = battleStatus]() mutable {
                        battleStatus = POP_BACK;
                    }));
        }
    });
    this->callbacks.push_back({
        [&battleStatus = battleStatus, &v = renderingVector, &w = this->window]() mutable {
                v.push_back(std::make_unique<DialogState>(
                    w,
                    "Got away safely...",
                    [&battleStatus = battleStatus]() mutable {
                        battleStatus = EXIT_COMBAT;
                    }));
            }
    });
}

CombatMenuState::CombatMenuState(sf::RenderWindow& window, rendVecRef renderingVector, hpRef hp, battleStatusRef battleStatus)
    : State(window),
    font(BATTLE_MENU_STATE_FONT),
    menuItems(
        static_cast<sf::Vector2f>(window.getSize()),
        1,
        2
    )
{
    window.setKeyRepeatEnabled(false);
    this->initMenu();
    this->initCallbacksVector(renderingVector, hp, battleStatus);
}

CombatMenuState::~CombatMenuState(){}

void CombatMenuState::update([[maybe_unused]]const sf::Time& dTime){}

void CombatMenuState::render(sf::RenderTarget& target){
    this->menuItems.render(target);
}
void CombatMenuState::handleEvent(const sf::Event& event, [[maybe_unused]]const sf::Time& dTime){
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
            std::invoke(this->callbacks.at(this->menuItems.getCurrentSelectedItem()));
        }
	}
}
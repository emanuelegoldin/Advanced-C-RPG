#ifndef COMBATMENUSTATE_H
#define COMBATMENUSTATE_H

#include "State.h"
#include "Selection.h"
#include "CombatState.h"
#include "Font.h"
#include <iostream>
#include <memory>

using rendVecRef = std::vector<std::unique_ptr<State>>&;
using battleStatusRef = CombatState::Status&;
using hpRef = int&;
class CombatMenuState:
    public State
{
    private:
        Font font;
        Selection<sf::Text> menuItems;
        int currentSelectedItem = 0;
        std::vector<std::function<void()>> callbacks;

        void initCallbacksVector(rendVecRef renderingVector, hpRef hp, battleStatusRef battleStatus);
        void initMenu();
    public:
        CombatMenuState(sf::RenderWindow& window, statesStackRef statesStack, rendVecRef renderingVector, hpRef hp, battleStatusRef battleStatus);
        virtual ~CombatMenuState();

        void pause(){};
	    void resume(){};
	    void update(const float& dTime);
	    void render(sf::RenderTarget& target);
	    void handleEvent(const sf::Event& event, const float& dTime);
	    void updateMousePositions();

        static inline constexpr const char* BATTLE_MENU_STATE_FONT = "fonts/alagard.ttf";
};

#endif
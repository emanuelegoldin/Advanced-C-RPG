#ifndef COMBATMENUSTATE_H
#define COMBATMENUSTATE_H

#include "State.h"
#include "Selection.h"
#include "SelectionItem.h"
#include "Font.h"
#include <iostream>
#include <memory>

using battleStatusRef = int&;
class CombatMenuState:
    public State
{
    private:
        Font font;
        Selection<sf::Text> menuItems;
        int currentSelectedItem = 0;
        std::vector<std::function<void()>> callbacks;

        void initCallbacksVector(std::vector<std::unique_ptr<State>>& renderingVector, battleStatusRef battleStatus);
        void initMenu();
    public:
        CombatMenuState(sf::RenderWindow& window, statesStackRef statesStack, std::vector<std::unique_ptr<State>>& renderingVector, battleStatusRef battleStatus);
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
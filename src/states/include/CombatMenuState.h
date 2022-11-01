#ifndef COMBATMENUSTATE_H
#define COMBATMENUSTATE_H

#include "State.h"
#include "Selection.h"
#include "Font.h"

class CombatMenuState:
    public State
{
    private:
        Font font;
        Selection menuItems;
    public:
        CombatMenuState(sf::RenderWindow& window);
        virtual ~CombatMenuState();

        void pause();
	    void resume();
	    void update(const float& dTime);
	    void render(sf::RenderTarget& target);
	    void handleEvent(const sf::Event& event, const float& dTime);
	    void updateMousePositions();
        void moveCursorLeft();
        void moveCursorRight();

        static inline constexpr const char* BATTLE_MENU_STATE_FONT = "fonts/alagard.ttf";
};

#endif
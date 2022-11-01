#ifndef COMBATSTATE_H
#define COMBATSTATE_H

#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Slime.h"
#include "State.h"
#include "CombatMenuState.h"

class CombatState:
    public State
{
    private:
        sf::RectangleShape background;
        Slime enemy;
        Player player;
        CombatMenuState combatMenu; 
        bool battleIsStarted;
        bool battleEnded;
    public:
        CombatState(sf::RenderWindow& window, std::stack<std::unique_ptr<State>>& stateStack);
        virtual ~CombatState();

        void pause(){};
	    void resume(){};
	    void update(const float& dTime);
	    void render(sf::RenderTarget& target);
	    void handleEvent(const sf::Event& event, const float& dTime);
	    void updateMousePositions(){};
};

#endif
#ifndef COMBATSTATE_H
#define COMBATSTATE_H

#include "Player.h"
#include "Slime.h"
#include "State.h"
class CombatState:
    public State
{
    private:
        sf::RectangleShape background;
        Slime enemy;
        Player player;
    public:
        enum class Status {INIT, SELECT_ACTION, END};
        Status status = Status::INIT;
        CombatState(sf::RenderWindow& window, statesVectorRef statesVector);
        virtual ~CombatState();

        void pause(){};
	    void resume(){};
	    void update(const float& dTime);
	    void render(sf::RenderTarget& target);
	    void handleEvent(const sf::Event& event, const float& dTime);
	    void updateMousePositions(){};
};

#endif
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
        Player& player;
        Slime enemy;
        std::vector<std::unique_ptr<State>> renderingVector = {};
        int enemyHp = 3;

        void initBackgroundElements();
        void renderBackgroundElements(sf::RenderTarget& target);
    public:
        enum class Status {EXIT_COMBAT, IDLE, INIT, LOSE, POP_BACK, WIN};
        Status status = Status::INIT;
        CombatState(sf::RenderWindow& window, statesStackRef statesStack, Player& player, Slime&& enemy);
        virtual ~CombatState();

        void pause(){};
	    void resume(){};
	    void update(const float& dTime);
	    void render(sf::RenderTarget& target);
	    void handleEvent(const sf::Event& event, const float& dTime);
	    void updateMousePositions(){};
};

#endif
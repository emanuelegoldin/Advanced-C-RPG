#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "Player.h"
#include "State.h"

class GameState :
    public State
{
private:
    Player player;

public:
    GameState(sf::RenderWindow& window, std::stack<std::unique_ptr<State>>& stateStack);
    virtual ~GameState();

    void pause();
    void resume();
    void update(const float& dTime);
    void render(sf::RenderTarget& target);
    void handleEvent(const sf::Event& event, const float& dTime);
};

#endif

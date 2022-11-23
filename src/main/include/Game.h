#ifndef GAME_H
#define GAME_H

#include <memory>

#include "CombatMenuState.h"
#include "CombatState.h"
#include "GameState.h"


class Game {

  private:
    Player player;

    std::unique_ptr<sf::RenderWindow> window;
    sf::Event sfmlEvent;

    sf::Clock dTimeClock;
    sf::Time dTime;

    std::stack<std::unique_ptr<State>> stateStack;

    void initWindow();
    void initStates();

  public:
    Game();
    ~Game();

    void run();
    void update();
    void updateSFMLEvents();
    void updateDTime();
    void render();

    void pushState(StateType stateType);
};

#endif
#ifndef GAME_H
#define GAME_H

#include <memory>
#include <stack>

#include "CombatMenuState.h"
#include "CombatState.h"
#include "GameConfig.h"
#include "GameState.h"
#include "ResourceLoader.h"

class Game {

  private:
    Player player;

    config::GameConfig config_;
    ResourceLoader loader_;
    std::unique_ptr<sf::RenderWindow> window;
    sf::Event sfmlEvent;

    sf::Clock dTimeClock;
    float dTime;

    std::stack<std::unique_ptr<State>> statesStack;

    void initWindow();
    void initStates();
    void updateStateStack();

  public:
    Game(const std::string& config_file);
    ~Game();

    void run();
    void update();
    void updateSFMLEvents();
    void updateDTime();
    void render();
};

#endif
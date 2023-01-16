#ifndef GAME_H
#define GAME_H

#include <memory>
#include <stack>

#include "AudioServices.h"
#include "CombatMenuState.h"
#include "CombatState.h"
#include "GameConfig.h"
#include "GameState.h"
#include "MusicService.h"
#include "ResourceLoader.h"
#include "SfxService.h"

class Game {

  private:
    config::GameConfig config_;
    ResourceLoader loader_;
    std::unique_ptr<sf::RenderWindow> window;
    MusicService musicService;
    SfxService sfxService;
    AudioServices soundServices;
    sf::Event sfmlEvent;

    sf::Clock dTimeClock;
    sf::Time dTime;

    std::stack<std::unique_ptr<State>> stateStack;

    const StateConfig state_config_;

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
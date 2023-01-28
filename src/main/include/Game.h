#pragma once

#include <memory>
#include <stack>

#include <SFML/Graphics.hpp>

#include "CombatState.h"
#include "GameConfig.h"
#include "GameState.h"
#include "MusicService.h"
#include "ResourceLoader.h"
#include "SfxService.h"

class Game {
  private:
    static constexpr uint32_t window_style = sf::Style::Titlebar | sf::Style::Close;

  private:
    config::GameConfig config_;
    ResourceLoader loader_;
    std::unique_ptr<sf::RenderWindow> window;
    MusicService musicService;
    SfxService sfxService;
    sf::Event sfmlEvent;

    sf::Clock dTimeClock;
    sf::Time dTime;

    std::stack<std::unique_ptr<State>> stateStack;

    const StateResources state_resources_;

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
#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <optional>

#include "Config.h"
#include "GameMap.h"
#include "Player.h"
#include "State.h"

#include "enemies/Slime.h"

class GameState : public State {
  private:
    bool debugEnabled;
    sf::Vector2u windowSize;

    GameMap gameMap;
    Player player;

    sf::View view;
    sf::RenderTexture renderTexture;
    sf::Sprite renderSprite;

    std::unique_ptr<Slime> enemy;

    // Functions
    void initDeferredRender();
    void initView();
    void updateView();

  public:
    explicit GameState(const StateConfig& config);

    // Functions
    const Player& getPlayer() const;

    void pause() override;
    void resume() override;
    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, sf::Time dTime) override;
};

#endif

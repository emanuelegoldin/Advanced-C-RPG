#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <optional>
#include <map>

#include "Player.h"
#include "State.h"
#include "ResourcePath.h"
#include "GameMap.h"

class GameState :
    public State
{
private:
    bool debugEnabled;
    sf::Vector2u windowSize;

    GameMap gameMap;
    Player player;

    sf::View view;
    sf::RenderTexture renderTexture;
    sf::Sprite renderSprite;

    // Functions
    void initDeferredRender();
    void initView();
    void updateView();
    void updatePlayerCollisions();

public:
    GameState(sf::RenderWindow& window);
    virtual ~GameState() = default;

    // Functions
    const Player& getPlayer() const;

    void pause() override;
    void resume() override;
    void update(const float &dTime) override;
    void render(sf::RenderTarget &target) override;
    void handleEvent(const sf::Event &event, const float& dTime) override;
};

#endif

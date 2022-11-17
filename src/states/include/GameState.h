#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <optional>

#include "Config.h"
#include "Map.h"
#include "Player.h"
#include "State.h"
#include "TileMap.h"
#include "TileSet.h"

class GameState : public State {
  private:
    sf::Vector2u windowSize;
    sf::Vector2i viewGridPosition;

    sf::View view;
    sf::RenderTexture renderTexture;
    sf::Sprite renderSprite;

    Player player;
    sf::Texture background;
    std::vector<TileSet> tileSets;
    std::vector<TileSetMap> tileSetMaps;
    std::vector<TileMap> tileMapRender;
    std::vector<Layer> layers;

    // Functions
    void initDeferredRender();
    void initView();
    void initMap();
    const TileSet& findTileSet(Layer& layer);

    static std::string readFile(const std::string& filename);

  public:
    GameState(sf::RenderWindow& window, const config::GameConfig& config);
    virtual ~GameState();

    // Functions
    const Player& getPlayer() const;

    void pause() override;
    void resume() override;
    void update(const float& dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, const float& dTime) override;
    void updateView();

    StateStatus status() const override;
    std::unique_ptr<State> nextState() const override;
};

#endif

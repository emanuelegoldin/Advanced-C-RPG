#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <optional>
#include <map>

#include "Player.h"
#include "Hitbox.h"
#include "State.h"
#include "Map.h"
#include "TileSet.h"
#include "TileMap.h"

class GameState :
    public State
{
private:
    int gridSize;
    bool debugEnabled;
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
    std::map<int, Hitbox> tileHitboxes;

    // Functions
    void initDeferredRender();
    void initView();
    void initMap();
    const TileSet &findTileSet(Layer &layer);
    void parseTileHitboxes(const std::string &tileSetJson);
    void renderTileHitboxes();

    static std::string readFile(const std::string& filename);
    static unsigned calculateVectorIndex(const unsigned &x, const unsigned &y, const int &width);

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
    void updateView();
};

#endif

#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "Player.h"
#include "State.h"
#include "Map.h"
#include "TileSet.h"
#include "TileMap.h"

class GameState :
    public State
{
private:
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
    void initView();
    void initMap();
    TileSet findTileSet(Layer& layer);

    static std::string readFile(const std::string& filename);

public:
    GameState(sf::RenderWindow& window);
    virtual ~GameState();

    void pause();
    void resume();
    void update(const float& dTime);
    void updateView();
    void render(sf::RenderTarget& target);
    void handleEvent(const sf::Event& event, const float& dTime);
};

#endif

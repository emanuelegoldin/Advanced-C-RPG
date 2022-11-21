#ifndef GAMEMAP_H
#define GAMEMAP_H

#include "Player.h"
#include "Map.h"
#include "TileSet.h"
#include "TileMap.h"
#include "Hitbox.h"
#include "ResourcePath.h"

// SFML includes
#include <SFML/Graphics.hpp>
#include <stack>
#include <memory>
#include <optional>

class GameMap {
private:
    int gridSize;
    sf::Vector2u worldSize;
    sf::Vector2u worldGridSize;
    sf::Vector2i viewGridPosition;

    sf::Texture background;
    std::vector<TileSet> tileSets;
    std::vector<TileSetMap> tileSetMaps;
    std::vector<TileMap> tileMapRender;
    std::vector<Layer> layers;
    std::unordered_map<int, Hitbox> tileHitboxes;

    const TileSet &findTileSet(Layer &layer);
    void parseTileHitboxes(const std::string &tileSetJson);

    sf::Vector2f calculatePositionAfterWorldBoundsCollision(const CollidableEntity &entity, sf::Vector2f currentPosition) const;
    sf::Vector2f calculatePositionAfterPlayerTileCollision(const CollidableEntity &entity, sf::Vector2f currentPosition) const;

    static std::string readFile(const std::string& filename);
    static unsigned calculateVectorIndex(const unsigned &x, const unsigned &y, const int &width);
    static bool isBottomCollision(const sf::FloatRect &tileHitboxBounds, const sf::FloatRect &playerBounds);
    static bool isTopCollision(const sf::FloatRect &tileHitboxBounds, const sf::FloatRect &playerBounds);
    static bool isRightCollision(const sf::FloatRect &tileHitboxBounds, const sf::FloatRect &playerBounds);
    static bool isLeftCollision(const sf::FloatRect &tileHitboxBounds, const sf::FloatRect &playerBounds);

public:
    GameMap();

    int getGridSize() const;
    void updateViewGridPosition(const sf::View &view);
    sf::Vector2f calculatePositionAfterCollisions(const CollidableEntity &entity) const;
    void render(sf::RenderTarget &target);
    void renderTileHitboxes(sf::RenderTarget &target, const sf::Vector2i &playerGridPosition);
};


#endif

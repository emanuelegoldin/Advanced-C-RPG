#pragma once

#include <cmath>
#include <filesystem>
#include <memory>
#include <optional>
#include <stack>

// SFML includes
#include <SFML/Graphics.hpp>

#include "Hitbox.h"
#include "Item.h"
#include "Map.h"
#include "Player.h"
#include "ResourcePath.h"
#include "TileMap.h"
#include "TileSet.h"
#include "enemies/Slime.h"
#include "MusicService.h"
#include "SfxService.h"
#include "Config.h"
#include "ItemLoader.h"
#include "Saveable.h"
#include "npcs/NPC.h"
#include "npcs/Boney.h"
#include "EntityManager.h"

class GameMap : public Saveable {
  private:
    bool gateOpen = false;

    int gridSize;
    float zoneSplitTop;
    unsigned maxTileIndex;
    sf::Vector2u worldSize;
    sf::Vector2u worldGridSize;
    sf::Vector2i viewGridPosition;
    sf::Vector2f playerSpawn;

    sf::Texture background;
    std::vector<TileSet> tileSets;
    std::vector<TileSetMap> tileSetMaps;
    std::vector<TileMap> tileMapRender;
    std::vector<Layer> layers;
    std::unordered_map<int, Hitbox> tileHitboxes;

    MusicService& musicService;
    SfxService& sfxService;
    EntityManager& entityManager;

    const ItemLoader& itemLoader;
//    std::vector<std::unique_ptr<Slime>> slimes;
//    std::vector<std::unique_ptr<Item>> items;
//    std::vector<std::unique_ptr<NPC>> npcs;

    const TileSet& findTileSet(Layer& layer) const;
    void parseTileHitboxes(const std::string& tileSetJson);
    void parseMapObjects(const std::vector<LayerObject>& layerObjects,
                         const config::Config& slime_config, const config::Config& boney_config,
                         const ResourceLoader& loader);

    sf::Vector2f calculatePositionAfterWorldBoundsCollision(const CollidableEntity& entity,
                                                            sf::Vector2f currentPosition) const;
    sf::Vector2f
    calculatePositionAfterPlayerTileCollision(const CollidableEntity& entity,
                                              sf::Vector2f currentEntityPosition) const;

    void renderTileHitbox(sf::RenderTarget& target, sf::Vector2i hitboxGridPosition,
                          const Layer& layer) const;
    sf::Vector2f calculatePositionAfterHitboxCollision(
        sf::Vector2f currentEntityPosition, const sf::FloatRect& entityBounds,
        const sf::FloatRect& lastEntityPositionBounds, sf::Vector2i hitboxGridPosition,
        const Layer& layer) const;
    bool isInsideWorldGrid(sf::Vector2i gridPosition) const;

    static std::string readFile(const std::string& filename);
    static unsigned calculateVectorIndex(unsigned x, unsigned y, int width);
    static bool isBottomCollision(const sf::FloatRect& tileHitboxBounds,
                                  const sf::FloatRect& playerBounds);
    static bool isTopCollision(const sf::FloatRect& tileHitboxBounds,
                               const sf::FloatRect& playerBounds);
    static bool isRightCollision(const sf::FloatRect& tileHitboxBounds,
                                 const sf::FloatRect& playerBounds);
    static bool isLeftCollision(const sf::FloatRect& tileHitboxBounds,
                                const sf::FloatRect& playerBounds);

    void loadEntities(const config::ConfigTable& config);
    void loadItems(const config::ConfigTable& config);
    void loadNPCs(const config::ConfigTable& config);

  public:
    GameMap(const ItemLoader& itemLoader, MusicService& musicService, SfxService& sfxService,
            EntityManager& entityManager);

    void init(const std::filesystem::path& root_path, const config::Config& map_config,
              const config::Config& slime_config, const config::Config& boney_config,
              const ResourceLoader& loader, sf::Vector2f viewSize);

    void openGate();
    void closeGate();
    int getGridSize() const;
    sf::Vector2u getWorldSize() const;
    sf::Vector2f getPlayerSpawn() const;
    std::vector<std::reference_wrapper<Enemy>>&  getEnemies();
    std::vector<std::reference_wrapper<Item>>& getItems() const;
    std::vector<std::reference_wrapper<NPC>>& getNPCs();
    void updateViewGridPosition(const sf::View& view);
    sf::Vector2f calculatePositionAfterCollisions(const CollidableEntity& entity) const;
    void updateAudio(sf::Vector2f position);
    void updateAudio(sf::Vector2f currentPosition, sf::Vector2f lastPosition);
    void playZone1Audio();
    void playZone2Audio();
    bool isInZone1(sf::Vector2f position);
    void render(sf::RenderTarget& target) const;
    void renderTileHitboxes(sf::RenderTarget& target, sf::Vector2i playerGridPosition) const;
    void saveAllEntities(config::ConfigTable& target) const;

    void saveTo(config::ConfigTable& target) const override;
    void loadFrom(const config::ConfigTable& config) override;
};

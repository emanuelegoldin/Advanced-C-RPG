#include "GameMap.h"

#include <fmt/core.h>

/*-- Helper functions --*/

template <class T>
static inline void saveAll(const std::vector<std::unique_ptr<T>>& saveables,
                           config::ConfigTable& target, const std::string& table_name);

/*-- GameMap implemenation --*/

GameMap::GameMap(const ItemLoader& itemLoader, MusicService& musicService, SfxService& sfxService)
    : musicService(musicService), sfxService(sfxService), itemLoader(itemLoader) {}

void GameMap::init(const std::filesystem::path& root_path, const config::Config& map_config,
                   const config::Config& slime_config, const config::Config& boney_config,
                   const ResourceLoader& loader, sf::Vector2f viewSize) {
    // Set standard player spawn. Will be overridden by spawn object defined in the map.
    playerSpawn = { 32.f, 64.f };

    // Parse map from map file
    const auto mapPath = root_path / map_config.value<std::string>({ "map" });
    std::string mapContent = readFile(mapPath.string());
    Map map(mapContent);

    gridSize = map.getTileWidth();
    worldGridSize = sf::Vector2u(map.getWidth(), map.getHeight());
    maxTileIndex = worldGridSize.x * worldGridSize.y - 1;
    worldSize = sf::Vector2u(map.getWidth() * gridSize, map.getHeight() * gridSize);
    sf::Vector2u viewGridSize = {
        static_cast<unsigned>(std::ceil(viewSize.x / static_cast<float>(gridSize))),
        static_cast<unsigned>(std::ceil(viewSize.y / static_cast<float>(gridSize)))
    };

    const auto tileset_path = root_path / map_config.value<std::string>({ "tileset_path" });

    // Parse tileSets from map
    tileSetMaps = map.getTileSetMap();
    for (auto& tileSetMap : tileSetMaps) {
        const auto tileSetMapPath = tileset_path / tileSetMap.getSource();
        const std::string& tileSetJson = readFile(tileSetMapPath.string());
        TileSet tileSet(tileSetMap.getFirstGId(), tileSetJson);
        tileSets.push_back(tileSet);
        parseTileHitboxes(tileSetJson);
    }

    // Get tiles/background from map
    layers = map.getLayers();
    for (auto& layer : layers) {
        if (layer.getType() == "tilelayer") {
            tileMapRender.emplace_back(worldGridSize, viewGridSize);
            tileMapRender.back().load(findTileSet(layer), layer, tileset_path);
        } else if (layer.getType() == "imagelayer") {
            background.loadFromFile(layer.getImage());
        } else if (layer.getType() == "objectgroup") {
            parseMapObjects(layer.getLayerObjects(), slime_config, boney_config, loader);
        }
    }

    // Parse zone split value
    zoneSplitTop = static_cast<float>(gridSize) * map_config.value<int>({ "zone_split_top" });
}

void GameMap::parseTileHitboxes(const std::string& tileSetJson) {
    rapidjson::Document tileSetDoc;
    tileSetDoc.Parse(tileSetJson.c_str());

    rapidjson::Value::Array tilesArray = tileSetDoc["tiles"].GetArray();
    for (size_t i = 0; i < tilesArray.Capacity(); i++) {
        rapidjson::Value::Array hitboxArray = tilesArray[i]["objectgroup"]["objects"].GetArray();
        sf::Vector2f position(0, 0);
        sf::Vector2f offset(hitboxArray[0]["x"].GetFloat(), hitboxArray[0]["y"].GetFloat());
        sf::Vector2f size(hitboxArray[0]["width"].GetFloat(), hitboxArray[0]["height"].GetFloat());
        tileHitboxes.insert({ tilesArray[i]["id"].GetInt() + 1, Hitbox(position, offset, size) });
    }
}

void GameMap::parseMapObjects(const std::vector<LayerObject>& layerObjects,
                              const config::Config& slime_config, const config::Config& boney_config,
                              const ResourceLoader& loader) {
    for (const LayerObject& layerObject : layerObjects) {
        const auto& objectClass = layerObject.getObjectClass();
        if (objectClass == "spawn") {
            playerSpawn = { layerObject.getX(), layerObject.getY() };
        } else if (objectClass == "item") {
            Item item = itemLoader.loadItemFromId(layerObject.getSpecifierId());
            item.getSprite().setPosition(layerObject.getX(), layerObject.getY());
            items.emplace_back(std::make_unique<Item>(item));
        } else if (objectClass == "enemy") {
            auto slime = std::make_unique<Slime>(slime_config, loader, sfxService);
            slime->setPosition(layerObject.getX(), layerObject.getY());
            slime->setQuestId(layerObject.getQuestId().value_or(0));
            slimes.emplace_back(std::move(slime));
        } else if (objectClass == "npc") {
            if (layerObject.getSpecifierId() == boney_config.value<int>({ "npc", "id" })) {
                auto npc = std::make_unique<Boney>(boney_config, loader, sfxService);
                npc->setPosition(layerObject.getX(), layerObject.getY());
                npcs.emplace_back(std::move(npc));
            }
        }
    }
}

std::string GameMap::readFile(const std::string& filename) {
    std::ifstream in(filename);
    std::string contents((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    return contents;
}

const TileSet& GameMap::findTileSet(Layer& layer) const {
    for (auto tileId : layer.getData()) {
        if (tileId != 0) {
            for (auto& tileSet : tileSets) {
                if (tileId >= tileSet.getFirstGid()) {
                    return tileSet;
                }
            }
        }
    }
    throw std::invalid_argument("The given layer does not have a corresponding tile set");
}

void GameMap::openGate() {
    gateOpen = true;
}

void GameMap::closeGate() {
    gateOpen = false;
}

unsigned GameMap::calculateVectorIndex(unsigned x, unsigned y, int width) {
    return x + y * width;
}

sf::Vector2f GameMap::calculatePositionAfterCollisions(const CollidableEntity& entity) const {
    sf::Vector2f currentPosition =
        calculatePositionAfterWorldBoundsCollision(entity, entity.getPosition());
    return calculatePositionAfterPlayerTileCollision(entity, currentPosition);
}

sf::Vector2f
GameMap::calculatePositionAfterWorldBoundsCollision(const CollidableEntity& entity,
                                                    sf::Vector2f currentPosition) const {
    sf::FloatRect entityBounds = entity.getGlobalBounds();
    sf::Vector2f worldSizeF(worldSize);
    if (entityBounds.left < 0.f) {
        currentPosition = { 0.f, entityBounds.top };
    } else if (entityBounds.left + entityBounds.width > worldSizeF.x) {
        currentPosition = { worldSizeF.x - entityBounds.width, entityBounds.top };
    }
    if (entityBounds.top < 0.f) {
        currentPosition = { entityBounds.left, 0.f };
    } else if (entityBounds.top + entityBounds.height > worldSizeF.y) {
        currentPosition = { entityBounds.left, worldSizeF.y - entityBounds.height };
    }
    return currentPosition;
}

sf::Vector2f
GameMap::calculatePositionAfterPlayerTileCollision(const CollidableEntity& entity,
                                                   sf::Vector2f currentEntityPosition) const {
    sf::Vector2i gridPosition = entity.getGridPosition(gridSize);
    sf::FloatRect entityBounds = entity.getGlobalBounds();
    sf::FloatRect lastEntityPositionBounds = entity.getLastPosition();
    for (const auto& layer : layers) {
        for (int offsetX = -1; offsetX <= 1; offsetX++) {
            for (int offsetY = -1; offsetY <= 1; offsetY++) {
                sf::Vector2i hitboxGridPosition(gridPosition.x + offsetX, gridPosition.y + offsetY);
                currentEntityPosition = calculatePositionAfterHitboxCollision(
                    currentEntityPosition, entityBounds, lastEntityPositionBounds,
                    hitboxGridPosition, layer);
            }
        }
    }
    return currentEntityPosition;
}

sf::Vector2f GameMap::calculatePositionAfterHitboxCollision(
    sf::Vector2f currentEntityPosition, const sf::FloatRect& entityBounds,
    const sf::FloatRect& lastEntityPositionBounds, sf::Vector2i hitboxGridPosition,
    const Layer& layer) const {
    if (!isInsideWorldGrid(hitboxGridPosition) || layer.getType() == "objectgroup")
        return currentEntityPosition;

    unsigned tileIndex =
        calculateVectorIndex(hitboxGridPosition.x, hitboxGridPosition.y, layer.getWidth());
    if (tileIndex > maxTileIndex)
        return currentEntityPosition;

    int tile = layer.getData()[tileIndex];
    auto hitboxIterator = tileHitboxes.find(tile);
    if (hitboxIterator != tileHitboxes.end()) {
        Hitbox hitbox = hitboxIterator->second;
        hitbox.setPosition(static_cast<float>(hitboxGridPosition.x * gridSize),
                           static_cast<float>(hitboxGridPosition.y * gridSize));
        sf::FloatRect tileHitboxBounds = hitbox.getGlobalBounds();

        if (hitbox.intersects(entityBounds)) {
            if (isBottomCollision(tileHitboxBounds, lastEntityPositionBounds)) {
                currentEntityPosition = { currentEntityPosition.x,
                                          tileHitboxBounds.top - entityBounds.height };
            } else if (isTopCollision(tileHitboxBounds, lastEntityPositionBounds)) {
                currentEntityPosition = { currentEntityPosition.x,
                                          tileHitboxBounds.top + tileHitboxBounds.height };
            }
            if (isRightCollision(tileHitboxBounds, lastEntityPositionBounds)) {
                currentEntityPosition = { tileHitboxBounds.left - entityBounds.width,
                                          currentEntityPosition.y };
            } else if (isLeftCollision(tileHitboxBounds, lastEntityPositionBounds)) {
                currentEntityPosition = { tileHitboxBounds.left + tileHitboxBounds.width,
                                          currentEntityPosition.y };
            }
        }
    }
    return currentEntityPosition;
}

bool GameMap::isBottomCollision(const sf::FloatRect& tileHitboxBounds,
                                const sf::FloatRect& playerBounds) {
    return playerBounds.top < tileHitboxBounds.top &&
           playerBounds.top + playerBounds.height <
               tileHitboxBounds.top + tileHitboxBounds.height &&
           playerBounds.left < tileHitboxBounds.left + tileHitboxBounds.width &&
           playerBounds.left + playerBounds.width > tileHitboxBounds.left;
}

bool GameMap::isTopCollision(const sf::FloatRect& tileHitboxBounds,
                             const sf::FloatRect& playerBounds) {
    return playerBounds.top > tileHitboxBounds.top &&
           playerBounds.top + playerBounds.height >
               tileHitboxBounds.top + tileHitboxBounds.height &&
           playerBounds.left < tileHitboxBounds.left + tileHitboxBounds.width &&
           playerBounds.left + playerBounds.width > tileHitboxBounds.left;
}

bool GameMap::isRightCollision(const sf::FloatRect& tileHitboxBounds,
                               const sf::FloatRect& playerBounds) {
    return playerBounds.left < tileHitboxBounds.left &&
           playerBounds.left + playerBounds.width <
               tileHitboxBounds.left + tileHitboxBounds.width &&
           playerBounds.top < tileHitboxBounds.top + tileHitboxBounds.height &&
           playerBounds.top + playerBounds.height > tileHitboxBounds.top;
}

bool GameMap::isLeftCollision(const sf::FloatRect& tileHitboxBounds,
                              const sf::FloatRect& playerBounds) {
    return playerBounds.left > tileHitboxBounds.left &&
           playerBounds.left + playerBounds.width >
               tileHitboxBounds.left + tileHitboxBounds.width &&
           playerBounds.top < tileHitboxBounds.top + tileHitboxBounds.height &&
           playerBounds.top + playerBounds.height > tileHitboxBounds.top;
}

int GameMap::getGridSize() const {
    return gridSize;
}

sf::Vector2u GameMap::getWorldSize() const {
    return worldSize;
}

sf::Vector2f GameMap::getPlayerSpawn() const {
    return playerSpawn;
}

std::vector<std::unique_ptr<Item>>& GameMap::getItems() {
    return items;
}

std::vector<std::unique_ptr<Slime>>& GameMap::getSlimes() {
    return slimes;
}

std::vector<std::unique_ptr<NPC>>& GameMap::getNPCs() {
    return npcs;
}

void GameMap::updateViewGridPosition(const sf::View& view) {
    viewGridPosition = sf::Vector2i(static_cast<int>(view.getCenter().x) / 16,
                                    static_cast<int>(view.getCenter().y) / 16);
}

void GameMap::updateAudio(sf::Vector2f position) {
    if (isInZone1(position)) {
        musicService.playMusic(MusicType::OpenWorld1);
        sfxService.playBackgroundSfx("birds_loop");
    } else {
        musicService.playMusic(MusicType::OpenWorld2);
    }
}

void GameMap::updateAudio(sf::Vector2f currentPosition, sf::Vector2f lastPosition) {
    if (!isInZone1(lastPosition) && isInZone1(currentPosition)) {
        playZone1Audio();
    } else if (isInZone1(lastPosition) && !isInZone1(currentPosition)) {
        playZone2Audio();
    }
}

void GameMap::playZone1Audio() {
    musicService.playMusic(MusicType::OpenWorld1);
    sfxService.playBackgroundSfx("birds_loop");
}

void GameMap::playZone2Audio() {
    musicService.playMusic(MusicType::OpenWorld2);
    sfxService.stopBackgroundSfx();
}

bool GameMap::isInZone1(sf::Vector2f position) {
    return position.y > zoneSplitTop;
}

void GameMap::render(sf::RenderTarget& target) const {
    for (size_t i = tileMapRender.size(); i > 0; i--) {
        if (!tileMapRender[i - 1].isOpenGateLayer() || gateOpen) {
            tileMapRender[i - 1].render(target, viewGridPosition);
        }
    }
    for (const auto& item : items) {
        target.draw(item->getSprite());
    }
    for (const auto& slime : slimes) {
        slime->render(target);
    }
    for (const auto& npc : npcs) {
        npc->render(target);
    }
}

void GameMap::renderTileHitboxes(sf::RenderTarget& target, sf::Vector2i playerGridPosition) const {
    for (const auto& layer : layers) {
        for (int offsetX = -1; offsetX <= 1; offsetX++) {
            for (int offsetY = -1; offsetY <= 1; offsetY++) {
                sf::Vector2i hitboxGridPosition(playerGridPosition.x + offsetX,
                                                playerGridPosition.y + offsetY);
                renderTileHitbox(target, hitboxGridPosition, layer);
            }
        }
    }
}

void GameMap::renderTileHitbox(sf::RenderTarget& target, sf::Vector2i hitboxGridPosition,
                               const Layer& layer) const {
    if (!isInsideWorldGrid(hitboxGridPosition) || layer.getType() == "objectgroup")
        return;

    unsigned tileIndex =
        calculateVectorIndex(hitboxGridPosition.x, hitboxGridPosition.y, layer.getWidth());
    if (tileIndex > maxTileIndex)
        return;

    int tile = layer.getData()[tileIndex];
    auto hitboxIterator = tileHitboxes.find(tile);
    if (hitboxIterator != tileHitboxes.end()) {
        Hitbox hitbox = hitboxIterator->second;
        hitbox.setPosition(static_cast<float>(hitboxGridPosition.x * gridSize),
                           static_cast<float>(hitboxGridPosition.y * gridSize));
        hitbox.render(target);
    }
}

bool GameMap::isInsideWorldGrid(sf::Vector2i gridPosition) const {
    return gridPosition.x >= 0 && gridPosition.x < static_cast<int>(worldGridSize.x) &&
           gridPosition.y >= 0 && gridPosition.y < static_cast<int>(worldGridSize.y);
}

void GameMap::saveTo(config::ConfigTable& target) const {
    saveAll(slimes, target, "entities");
    saveAll(items, target, "items");
    saveAll(npcs, target, "npcs");

    target.set({ "gateOpen" }, gateOpen);
}

template <class T>
static inline void saveAll(const std::vector<std::unique_ptr<T>>& saveables,
                           config::ConfigTable& target, const std::string& table_name) {
    target.createArrayOfTables({ table_name }, saveables.size());
    std::vector<config::ConfigTable> tables = target.arrayOfTables({ table_name });

    for (size_t i = 0; i < saveables.size(); ++i) {
        const auto& saveable = saveables[i];
        auto& table = tables[i];
        saveable->saveTo(table);
    }
}

void GameMap::loadFrom(const config::ConfigTable& config) {
    loadEntities(config);
    loadItems(config);
    loadNPCs(config);

    gateOpen = config.value<decltype(gateOpen)>({ "gateOpen" });
}

void GameMap::loadEntities(const config::ConfigTable& config) {
    auto entitiy_entires = config.arrayOfTables({ "entities" });
    size_t entity_load_count = std::min(entitiy_entires.size(), slimes.size());

    for (size_t i = 0; i < entity_load_count; ++i) {
        slimes[i]->loadFrom(entitiy_entires[i]);
    }
}

void GameMap::loadItems(const config::ConfigTable& config) {
    items.clear();
    auto item_entries = config.arrayOfTables({ "items" });

    for (size_t i = 0; i < item_entries.size(); ++i) {
        const auto& item_config = item_entries[i];
        uint32_t item_id = item_config.value<uint32_t>({ "id" });

        std::unique_ptr<Item> item = std::make_unique<Item>(itemLoader.loadItemFromId(item_id));
        item->loadFrom(item_config);
        items.emplace_back(std::move(item));
    }
}

void GameMap::loadNPCs(const config::ConfigTable& config) {
    auto npc_entries = config.arrayOfTables({ "npcs" });
    size_t npc_load_count = std::min(npc_entries.size(), npcs.size());

    for (size_t i = 0; i < npc_load_count; ++i) {
        npcs[i]->loadFrom(npc_entries[i]);
    }
}
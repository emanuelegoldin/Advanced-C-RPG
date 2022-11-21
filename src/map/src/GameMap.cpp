#include "GameMap.h"

GameMap::GameMap() {
    // Parse map from map file
    const ResourcePath mapPath("assets/maps/TestMap.json");
    std::string mapContent = readFile(mapPath.path().string());
    Map map(mapContent);

    gridSize = map.getTileWidth();
    worldGridSize = sf::Vector2u(map.getWidth(), map.getHeight());
    worldSize = sf::Vector2u(map.getWidth() * gridSize, map.getHeight() * gridSize);

    // Parse tileSets from map
    tileSetMaps = map.getTileSetMap();
    for (auto &tileSetMap: tileSetMaps) {
        const ResourcePath tileSetMapPath("assets/tilesets/" + tileSetMap.getSource());
        const std::string &tileSetJson = readFile(tileSetMapPath.path().string());
        TileSet tileSet(tileSetMap.getFirstGId(), tileSetJson);
        tileSets.push_back(tileSet);
        parseTileHitboxes(tileSetJson);
    }

    // Get tiles/background from map
    layers = map.getLayers();
    for (auto &layer: layers) {
        if (layer.getType() == "tilelayer") {
            tileMapRender.emplace_back();
            tileMapRender.back().load(findTileSet(layer), layer);
        } else if (layer.getType() == "imagelayer") {
            background.loadFromFile(layer.getImage());
        }
    }
}

void GameMap::parseTileHitboxes(const std::string &tileSetJson) {
    rapidjson::Document tileSetDoc;
    tileSetDoc.Parse(tileSetJson.c_str());

    rapidjson::Value::Array tilesArray = tileSetDoc["tiles"].GetArray();
    for (size_t i = 0; i < tilesArray.Capacity(); i++) {
        rapidjson::Value::Array hitboxArray = tilesArray[i]["objectgroup"]["objects"].GetArray();
        sf::Vector2f position(0, 0);
        sf::Vector2f offset(hitboxArray[0]["x"].GetFloat(), hitboxArray[0]["y"].GetFloat());
        sf::Vector2f size(hitboxArray[0]["width"].GetFloat(), hitboxArray[0]["height"].GetFloat());
        tileHitboxes.insert({tilesArray[i]["id"].GetInt() + 1, Hitbox(position, offset, size)});
    }
}

std::string GameMap::readFile(const std::string &filename) {
    std::ifstream in(filename);
    std::string contents((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    return contents;
}

const TileSet &GameMap::findTileSet(Layer &layer) {
    for (auto tileId: layer.getData()) {
        if (tileId != 0) {
            for (auto &tileSet: tileSets) {
                if (tileId >= tileSet.getFirstGid()) {
                    return tileSet;
                }
            }
        }
    }
    throw std::invalid_argument("The given layer does not have a corresponding tile set");
}

unsigned GameMap::calculateVectorIndex(const unsigned &x, const unsigned &y, const int &width) {
    return x + y * width;
}

sf::Vector2f GameMap::calculatePositionAfterCollisions(const CollidableEntity &entity) const {
    sf::Vector2f currentPosition = calculatePositionAfterWorldBoundsCollision(entity, entity.getPosition());
    return calculatePositionAfterPlayerTileCollision(entity, currentPosition);
}

sf::Vector2f GameMap::calculatePositionAfterWorldBoundsCollision(const CollidableEntity &entity, sf::Vector2f currentPosition) const {
    sf::FloatRect entityBounds = entity.getGlobalBounds();
    sf::Vector2f worldSizeF(worldSize);
    if (entityBounds.left < 0.f) {
        currentPosition = {0.f, entityBounds.top};
    } else if (entityBounds.left + entityBounds.width > worldSizeF.x) {
        currentPosition = {worldSizeF.x - entityBounds.width, entityBounds.top};
    }
    if (entityBounds.top < 0.f) {
        currentPosition = {entityBounds.left, 0.f};
    } else if (entityBounds.top + entityBounds.height > worldSizeF.y) {
        currentPosition = {entityBounds.left, worldSizeF.y - entityBounds.height};
    }
    return currentPosition;
}

sf::Vector2f GameMap::calculatePositionAfterPlayerTileCollision(const CollidableEntity &entity, sf::Vector2f currentPosition) const {
    sf::Vector2i gridPosition = entity.getGridPosition(gridSize);
    sf::FloatRect playerBounds = entity.getGlobalBounds();
    sf::FloatRect lastPlayerPositionBounds = entity.getLastPosition();
    unsigned maxIndex = worldGridSize.x * worldGridSize.y - 1;
    for (const auto &layer: layers) {
        for (int offsetX = -1; offsetX <= 1; offsetX++) {
            for (int offsetY = -1; offsetY <= 1; offsetY++) {
                if (gridPosition.x + offsetX >= 0 && gridPosition.x + offsetX < static_cast<int>(worldGridSize.x)
                    && gridPosition.y + offsetY >= 0 && gridPosition.y + offsetY < static_cast<int>(worldGridSize.y)) {
                    unsigned tileIndex = calculateVectorIndex(
                            gridPosition.x + offsetX, gridPosition.y + offsetY, layer.getWidth()
                    );
                    if (tileIndex <= maxIndex) {
                        int tile = layer.getData()[tileIndex];
                        auto hitboxIterator = tileHitboxes.find(tile);
                        if (hitboxIterator != tileHitboxes.end()) {
                            Hitbox hitbox = hitboxIterator->second;
                            hitbox.setPosition(static_cast<float>((gridPosition.x + offsetX) * gridSize),
                                               static_cast<float>((gridPosition.y + offsetY) * gridSize));
                            sf::FloatRect tileHitboxBounds = hitbox.getGlobalBounds();

                            if (hitbox.intersects(playerBounds)) {
                                if (isBottomCollision(tileHitboxBounds, lastPlayerPositionBounds)) {
                                    currentPosition = {currentPosition.x, tileHitboxBounds.top - lastPlayerPositionBounds.height};
                                } else if (isTopCollision(tileHitboxBounds, lastPlayerPositionBounds)) {
                                    currentPosition = {currentPosition.x, tileHitboxBounds.top + tileHitboxBounds.height};
                                }
                                if (isRightCollision(tileHitboxBounds, lastPlayerPositionBounds)) {
                                    currentPosition = {tileHitboxBounds.left - lastPlayerPositionBounds.width, currentPosition.y};
                                } else if (isLeftCollision(tileHitboxBounds, lastPlayerPositionBounds)) {
                                    currentPosition = {tileHitboxBounds.left + tileHitboxBounds.width, currentPosition.y};
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return currentPosition;
}

bool GameMap::isBottomCollision(const sf::FloatRect &tileHitboxBounds, const sf::FloatRect &playerBounds) {
    return playerBounds.top < tileHitboxBounds.top
           && playerBounds.top + playerBounds.height < tileHitboxBounds.top + tileHitboxBounds.height
           && playerBounds.left < tileHitboxBounds.left + tileHitboxBounds.width
           && playerBounds.left + playerBounds.width > tileHitboxBounds.left;
}

bool GameMap::isTopCollision(const sf::FloatRect &tileHitboxBounds, const sf::FloatRect &playerBounds) {
    return playerBounds.top > tileHitboxBounds.top
           && playerBounds.top + playerBounds.height > tileHitboxBounds.top + tileHitboxBounds.height
           && playerBounds.left < tileHitboxBounds.left + tileHitboxBounds.width
           && playerBounds.left + playerBounds.width > tileHitboxBounds.left;
}

bool GameMap::isRightCollision(const sf::FloatRect &tileHitboxBounds, const sf::FloatRect &playerBounds) {
    return playerBounds.left < tileHitboxBounds.left
           && playerBounds.left + playerBounds.width < tileHitboxBounds.left + tileHitboxBounds.width
           && playerBounds.top < tileHitboxBounds.top + tileHitboxBounds.height
           && playerBounds.top + playerBounds.height > tileHitboxBounds.top;
}

bool GameMap::isLeftCollision(const sf::FloatRect &tileHitboxBounds, const sf::FloatRect &playerBounds) {
    return playerBounds.left > tileHitboxBounds.left
           && playerBounds.left + playerBounds.width > tileHitboxBounds.left + tileHitboxBounds.width
           && playerBounds.top < tileHitboxBounds.top + tileHitboxBounds.height
           && playerBounds.top + playerBounds.height > tileHitboxBounds.top;
}

int GameMap::getGridSize() const {
    return gridSize;
}

void GameMap::updateViewGridPosition(const sf::View &view) {
    viewGridPosition = sf::Vector2i(static_cast<int>(view.getCenter().x) / 16, static_cast<int>(view.getCenter().y) / 16);
}

void GameMap::render(sf::RenderTarget &target) {
    for (size_t i = tileMapRender.size(); i > 0; i--) {
        target.draw(tileMapRender[i - 1]);
    }
}

void GameMap::renderTileHitboxes(sf::RenderTarget &target, const sf::Vector2i &playerGridPosition) {
    unsigned maxIndex = worldGridSize.x * worldGridSize.y - 1;
    for (const auto &layer: layers) {
        for (int offsetX = -1; offsetX <= 1; offsetX++) {
            for (int offsetY = -1; offsetY <= 1; offsetY++) {
                if (playerGridPosition.x + offsetX >= 0 && playerGridPosition.x + offsetX < static_cast<int>(worldGridSize.x)
                    && playerGridPosition.y + offsetY >= 0 && playerGridPosition.y + offsetY < static_cast<int>(worldGridSize.y)) {
                    unsigned tileIndex = calculateVectorIndex(
                            playerGridPosition.x + offsetX, playerGridPosition.y + offsetY, layer.getWidth()
                    );
                    if (tileIndex <= maxIndex) {
                        int tile = layer.getData()[tileIndex];
                        if (tileHitboxes.contains(tile)) {
                            Hitbox hitbox = tileHitboxes[tile];
                            hitbox.setPosition(static_cast<float>((playerGridPosition.x + offsetX) * gridSize),
                                               static_cast<float>((playerGridPosition.y + offsetY) * gridSize));
                            hitbox.render(target);
                        }
                    }
                }
            }
        }
    }
}

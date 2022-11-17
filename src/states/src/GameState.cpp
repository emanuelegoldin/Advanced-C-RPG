#include <cmath>
#include "GameState.h"
#include "ResourcePath.h"

GameState::GameState(sf::RenderWindow &window)
        : State(window), windowSize(window.getSize()) {
    window.setKeyRepeatEnabled(false);

    debugEnabled = false;

    initDeferredRender();
    initView();
    initMap();
    player.setPosition(32.f, 64.f);
}

void GameState::initDeferredRender() {
    renderTexture.create(windowSize.x, windowSize.y);

    renderSprite.setTexture(renderTexture.getTexture());
    renderSprite.setTextureRect(sf::IntRect(0, 0, windowSize.x, windowSize.y));
}

void GameState::initView() {
    view.setSize(sf::Vector2f(windowSize.x, windowSize.y));
    view.setCenter(sf::Vector2f(windowSize.x / 2, windowSize.y / 2));
    view.zoom(0.5f);
}

void GameState::initMap() {
    // Parse map from map file
    const ResourcePath mapPath("assets/maps/TestMap.json");
    std::string mapContent = readFile(mapPath.path().string());
    Map map(mapContent);

    gridSize = map.getTileWidth();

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

const TileSet &GameState::findTileSet(Layer &layer) {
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

void GameState::parseTileHitboxes(const std::string &tileSetJson) {
    rapidjson::Document tileSetDoc;
    tileSetDoc.Parse(tileSetJson.c_str());

    rapidjson::Value::Array tilesArray = tileSetDoc["tiles"].GetArray();
    for (size_t i = 0; i < tilesArray.Capacity(); i++) {
        rapidjson::Value::Array hitboxArray = tilesArray[i]["objectgroup"]["objects"].GetArray();
        tileHitboxes.insert({
                                    tilesArray[i]["id"].GetInt() + 1,
                                    Hitbox(0, 0,
                                           hitboxArray[0]["x"].GetFloat(), hitboxArray[0]["y"].GetFloat(),
                                           hitboxArray[0]["width"].GetFloat(), hitboxArray[0]["height"].GetFloat())
                            });
    }
}

std::string GameState::readFile(const std::string &filename) {
    std::ifstream in(filename);
    std::string contents((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    return contents;
}

unsigned GameState::calculateVectorIndex(const unsigned &x, const unsigned &y, const int &width) {
    return x + y * width;
}

void GameState::pause() {
    isPaused = true;
    std::cout << "GameState paused!" << std::endl;
}

void GameState::resume() {
    isPaused = false;
    std::cout << "GameState resumed!" << std::endl;
}

void GameState::update(const float &dTime) {
    updateMousePositions(std::optional<std::reference_wrapper<sf::View>>{view});
    updateView();
    player.update(dTime);
}

void GameState::render(sf::RenderTarget &target) {
    // Draw everything to renderTexture
    renderTexture.clear();
    renderTexture.setView(view);
    for (size_t i = tileMapRender.size(); i > 0; i--) {
        renderTexture.draw(tileMapRender[i - 1]);
    }

    if (debugEnabled) {
        renderTileHitboxes();
    }

    player.render(renderTexture);
    renderTexture.setView(window.getDefaultView());

    // Draw renderTexture on target
    renderTexture.display();
    target.draw(renderSprite);
}

void GameState::renderTileHitboxes() {
    sf::Vector2u gridPosition = player.getGridPosition(gridSize);
    std::vector<sf::Vector2i> hitboxFilter = {
            {-1, -1},
            {0,  -1},
            {1,  -1},
            {-1, 0},
            {0,  0},
            {1,  0},
            {-1, 1},
            {0,  1},
            {1,  1}
    };
    for (const auto &layer: layers) {
        unsigned maxIndex = layer.getWidth() * layer.getHeight() - 1;
        for (sf::Vector2i filter: hitboxFilter) {
            unsigned int tileIndex = calculateVectorIndex(
                    gridPosition.x + filter.x, gridPosition.y + filter.y, layer.getWidth()
            );
            if (tileIndex > 0 && tileIndex <= maxIndex) {
                int tile = layer.getData()[tileIndex];
                Hitbox hitbox = tileHitboxes[tile];
                hitbox.setPosition((gridPosition.x + filter.x) * gridSize, (gridPosition.y + filter.y) * gridSize);
                hitbox.render(renderTexture);
            }
        }
    }
}

void GameState::handleEvent(const sf::Event &event, const float &dTime) {
    (void) dTime;
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            if (!isPaused) {
                pause();
            } else {
                resume();
            }
        } else if (event.key.code == sf::Keyboard::F1) {
            debugEnabled = !debugEnabled;
        } else if (event.key.code == sf::Keyboard::A) {
            player.moveLeft = true;
        } else if (event.key.code == sf::Keyboard::D) {
            player.moveRight = true;
        } else if (event.key.code == sf::Keyboard::W) {
            player.moveUp = true;
        } else if (event.key.code == sf::Keyboard::S) {
            player.moveDown = true;
        }
    }

    if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::A) {
            player.moveLeft = false;
        } else if (event.key.code == sf::Keyboard::D) {
            player.moveRight = false;
        } else if (event.key.code == sf::Keyboard::W) {
            player.moveUp = false;
        } else if (event.key.code == sf::Keyboard::S) {
            player.moveDown = false;
        }
    }
}

void GameState::updateView() {
    view.setCenter(std::floor(player.getPosition().x * 10) / 10, std::floor(player.getPosition().y * 10) / 10);

    viewGridPosition.x = static_cast<int>(view.getCenter().x) / 16;
    viewGridPosition.y = static_cast<int>(view.getCenter().y) / 16;
}

const Player &GameState::getPlayer() const {
    return player;
}

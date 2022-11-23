#include "GameState.h"
#include "CombatState.h"
#include "MainMenuState.h"

#include <filesystem>

#include "CombatState.h"
#include "Slime.h"

GameState::GameState(const StateConfig& config)
    : State(config), windowSize(window().getSize()), player(entityConfig("player"), loader()) {
    window().setKeyRepeatEnabled(false);

    this->initDeferredRender();
    this->initView();
    this->initMap();
    this->player.setPosition(32.f, 64.f);
}

GameState::~GameState() = default;

void GameState::initDeferredRender() {
    this->renderTexture.create(this->windowSize.x, this->windowSize.y);

    this->renderSprite.setTexture(this->renderTexture.getTexture());
    this->renderSprite.setTextureRect(sf::IntRect(0, 0, this->windowSize.x, this->windowSize.y));
}

void GameState::initView() {
    this->view.setSize(sf::Vector2f(this->windowSize.x, this->windowSize.y));
    this->view.setCenter(sf::Vector2f(this->windowSize.x / 2, this->windowSize.y / 2));
    this->view.zoom(0.5f);
}

void GameState::initMap() {
    // Parse map from map file
    std::string target_map{ stateConfig("game").value<std::string>({ "map" }) };
    const auto& map_config = mapConfig(target_map);

    const std::filesystem::path root_path = state_config.config.rootPath();

    const auto mapPath = root_path / map_config.value<std::string>({ "map" });
    std::string mapContent = readFile(mapPath.string());
    Map map(mapContent);

    const auto tileset_path = root_path / map_config.value<std::string>({ "tileset_path" });
    const auto tileSetMapPath = tileset_path / map_config.value<std::string>({ "tileset_name" });

    // Parse tileSets from map
    tileSetMaps = map.getTileSetMap();
    for (auto& tileSetMap : tileSetMaps) {
        // TODO: Known limitation that only 1 tileset map is loaded
        //       There could be more but the question is how to handle this in the config file
        TileSet tileSet(tileSetMap.getFirstGId(), readFile(tileSetMapPath.string()));
        tileSets.push_back(tileSet);
    }

    // Get tiles/background from map
    layers = map.getLayers();
    for (auto& layer : layers) {
        if (layer.getType() == "tilelayer") {
            tileMapRender.emplace_back();
            tileMapRender.back().load(findTileSet(layer), layer, tileset_path);
        } else if (layer.getType() == "imagelayer") {
            background.loadFromFile(layer.getImage());
        }
    }
}

std::string GameState::readFile(const std::string& filename) {
    std::ifstream in(filename);
    std::string contents((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    return contents;
}

const TileSet& GameState::findTileSet(Layer& layer) {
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

void GameState::pause() {
    this->status = StateStatus::Paused;
    this->player.moveLeft = false;
    this->player.moveDown = false;
    this->player.moveRight = false;
    this->player.moveUp = false;
    std::cout << "GameState paused!" << std::endl;
}

void GameState::resume() {
    std::cout << "GameState resumed!" << std::endl;
    status = StateStatus::Running;
}

void GameState::update(sf::Time dTime) {
    this->updateMousePositions(std::optional<std::reference_wrapper<sf::View>>{ view });
    this->updateView();
    this->player.update(dTime);
}

void GameState::render(sf::RenderTarget& target) {
    // Draw everything to renderTexture
    this->renderTexture.clear();
    this->renderTexture.setView(this->view);
    for (size_t i = tileMapRender.size(); i > 0; i--) {
        this->renderTexture.draw(tileMapRender[i - 1]);
    }
    this->player.render(this->renderTexture);
    this->renderTexture.setView(window().getDefaultView());

    // Draw renderTexture on target
    this->renderTexture.display();
    target.draw(this->renderSprite);
}

void GameState::handleEvent(const sf::Event& event, sf::Time dTime) {
    (void)dTime;
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            if (this->getStatus() != StateStatus::Paused) {
                this->pause();
            } else {
                this->resume();
            }
        } else if (event.key.code == sf::Keyboard::A) {
            this->player.moveLeft = true;
        } else if (event.key.code == sf::Keyboard::D) {
            this->player.moveRight = true;
        } else if (event.key.code == sf::Keyboard::W) {
            this->player.moveUp = true;
        } else if (event.key.code == sf::Keyboard::S) {
            this->player.moveDown = true;
        } else if (event.key.code == sf::Keyboard::C) {
            std::cout << "C Pressed" << std::endl;
            nextState = std::make_unique<CombatState>(state_config, player,
                                                      Slime(entityConfig("slime"), loader()));
            status = StateStatus::AddState;
        } else if (event.key.code == sf::Keyboard::Q) {
            this->status = StateStatus::Finished;
        }
    }

    if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::A) {
            this->player.moveLeft = false;
        } else if (event.key.code == sf::Keyboard::D) {
            this->player.moveRight = false;
        } else if (event.key.code == sf::Keyboard::W) {
            this->player.moveUp = false;
        } else if (event.key.code == sf::Keyboard::S) {
            this->player.moveDown = false;
        }
    }
}

void GameState::updateView() {
    this->view.setCenter(this->player.getPosition());

    this->viewGridPosition.x = static_cast<int>(this->view.getCenter().x) / 16;
    this->viewGridPosition.y = static_cast<int>(this->view.getCenter().y) / 16;
}

const Player& GameState::getPlayer() const {
    return player;
}

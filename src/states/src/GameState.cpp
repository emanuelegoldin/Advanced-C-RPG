#include <cmath>
#include <filesystem>

#include "CombatState.h"
#include "GameState.h"
#include "InventoryDialog.h"
#include "enemies/Slime.h"

GameState::GameState(const StateConfig& config, const AudioServices& audioServices)
    : State(config, audioServices), windowSize(window().getSize()),
      gameMap(itemLoader, audioServices),
      player(entityConfig("player"), loader(), audioServices.sfxService),
      itemLoader(itemConfig("items"), loader()) {

    window().setKeyRepeatEnabled(false);
    debugEnabled = false;
    initDeferredRender();
    initView();
    gameMap.init(state_config.config.rootPath(),
                 mapConfig(stateConfig("game").value<std::string>({ "map" })),
                 entityConfig("slime"), loader(), view.getSize());
    initInventoryDialog();
    player.setPosition(gameMap.getPlayerSpawn());

    if (player.getPosition().y > gameMap.getZoneSplitTop()) {
        audioServices.musicService.playMusic(MusicType::OpenWorld1);
    } else {
        audioServices.musicService.playMusic(MusicType::OpenWorld2);
    }
}

void GameState::initDeferredRender() {
    renderTexture.create(windowSize.x, windowSize.y);

    renderSprite.setTexture(renderTexture.getTexture());
    renderSprite.setTextureRect(
        sf::IntRect(0, 0, static_cast<int>(windowSize.x), static_cast<int>(windowSize.y)));
}

void GameState::initView() {
    view.setSize(sf::Vector2f(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y)));
    view.setCenter(
        sf::Vector2f(static_cast<float>(windowSize.x) / 2, static_cast<float>(windowSize.y) / 2));
    view.zoom(0.5f);
}

void GameState::initInventoryDialog() {
    this->ui_components[inventory_dialog] = std::make_unique<InventoryDialog>(
        sf::Vector2f(0, 0),
        sf::Vector2f(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y)),
        itemLoader, player, stateConfig("inventory"), loader());
}

void GameState::pause() {
    status = StateStatus::Paused;
    player.moveLeft = false;
    player.moveDown = false;
    player.moveRight = false;
    player.moveUp = false;
    std::cout << "GameState paused!" << std::endl;
}

void GameState::resume() {
    status = StateStatus::Running;
    if (player.getPosition().y > gameMap.getZoneSplitTop()) {
        audioServices.musicService.playMusic(MusicType::OpenWorld1);
        audioServices.sfxService.playBackgroundSfx("birds_loop");
    } else {
        audioServices.musicService.playMusic(MusicType::OpenWorld2);
    }
    std::cout << "GameState resumed!" << std::endl;
}

void GameState::update(sf::Time dTime) {
    updateMousePositions(std::optional<std::reference_wrapper<sf::View>>{ view });
    updateView();
    player.update(dTime);
    player.setPosition(gameMap.calculatePositionAfterCollisions(player));
    checkForEnemyCollision();
    for (auto& ui_component : this->ui_components) {
        ui_component.second->update(mousePosView, mousePosWindow);
    }
    gameMap.updateAudio({ player.getLastPosition().left, player.getLastPosition().top },
                        player.getPosition());
}

void GameState::checkForEnemyCollision() {
    for (auto& slime : gameMap.getSlimes()) {
        if (slime->isOnMap() && slime->getGlobalBounds().intersects(player.getGlobalBounds())) {
            nextState =
                std::make_unique<CombatState>(state_config, audioServices, player, *slime.get());
            status = StateStatus::AddState;
            slime->setShowOnMap();
        }
    }
}

void GameState::render(sf::RenderTarget& target) {
    // Draw everything to renderTexture
    renderTexture.clear();
    renderTexture.setView(view);
    gameMap.render(renderTexture);

    player.render(renderTexture);

    // Render Hitboxes in debug mode (F1)
    if (debugEnabled) {
        gameMap.renderTileHitboxes(renderTexture, player.getGridPosition(gameMap.getGridSize()));
        player.renderHitbox(renderTexture);
    }

    renderTexture.setView(window().getDefaultView());

    // Draw renderTexture on target
    renderTexture.display();
    target.draw(renderSprite);
    if (showInventory) {
        showInventoryDialog(target);
    } else {
        hideInventoryDialog();
    }
}

void GameState::handleEvent(const sf::Event& event, sf::Time dTime) {
    (void)dTime;
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            if (getStatus() != StateStatus::Paused) {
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
        } else if (event.key.code == sf::Keyboard::E) {
            interactWithItem();
        } else if (event.key.code == sf::Keyboard::I || event.key.code == sf::Keyboard::Tab) {
            if (status != StateStatus::Paused) {
                showInventory = !showInventory;
                if (showInventory) {
                    playSfx("chest_open_1");
                } else {
                    playSfx("chest_close_1");
                }
            }
        } else if (event.key.code == sf::Keyboard::Q) {
            status = StateStatus::Finished;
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

    if (event.type == sf::Event::LostFocus) {
        pause();
    }

    if (event.type == sf::Event::GainedFocus) {
        resume();
    }
    for (auto& child : ui_components) {
        child.second->handleEvent(event);
    }
}

void GameState::interactWithItem() {
    std::vector<std::reference_wrapper<std::unique_ptr<Item>>> interactedItems;
    std::vector<std::unique_ptr<Item>>& items = gameMap.getItems();
    for (auto& item : items) {
        if (item->sprite.getGlobalBounds().intersects(player.getGlobalBounds())) {
            playSfx("sack_open_1");
            player.getInventory().addItemsToInventory(item->getItemId(), 1);
            interactedItems.emplace_back(item);
        }
    }
    for (const auto& interactedItem : interactedItems) {
        items.erase(std::remove(items.begin(), items.end(), interactedItem.get()), items.end());
    }
}

void GameState::playSfx(const std::string& sfxName) {
    auto buffer = audioServices.sfxService.getSfxBuffer(sfxName);
    if (buffer.has_value()) {
        sfx.setBuffer(buffer->get());
        sfx.play();
    }
}

void GameState::updateView() {
    sf::Vector2f viewSize = view.getSize();
    sf::Vector2u worldSize = gameMap.getWorldSize();
    sf::Vector2f lowerBounds = { viewSize.x / 2, viewSize.y / 2 };
    sf::Vector2f upperBounds = { static_cast<float>(worldSize.x) - viewSize.x / 2,
                                 static_cast<float>(worldSize.y) - viewSize.y / 2 };

    view.setCenter(
        std::clamp(std::floor(player.getPosition().x * 10) / 10, lowerBounds.x, upperBounds.x),
        std::clamp(std::floor(player.getPosition().y * 10) / 10, lowerBounds.y, upperBounds.y));
    gameMap.updateViewGridPosition(view);
}

const Player& GameState::getPlayer() const {
    return player;
}

void GameState::showInventoryDialog(sf::RenderTarget& target) {
    this->ui_components[inventory_dialog]->renderSelfAndChildren(target);
}

void GameState::hideInventoryDialog() {
    this->ui_components[inventory_dialog]->resetState();
}

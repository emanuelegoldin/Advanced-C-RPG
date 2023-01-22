#include "GameState.h"

#include <cmath>
#include <filesystem>
#include <iostream>

#include <fmt/core.h>

#include "CombatState.h"
#include "InventoryDialog.h"
#include "PauseMenuState.h"
#include "enemies/Slime.h"
#include <fmt/core.h>

#include "Save.h"
#include "Saveable.h"

GameState::GameState(const StateResources& resources)
    : State(resources), windowSize(window().getSize()),
      gameMap(itemLoader, resources.musicService, resources.sfxService),
      player(entityConfig("player"), loader(), resources.sfxService),
      itemLoader(itemConfig("items"), loader()),
      stats_dialog_(guiConfig("stats_dialog")), message_dialog_{ DialogBox(stateConfig("game")),
                                                                 sf::seconds(10.0f) },
      pause_result_{ PauseMenuAction::Continue, std::nullopt } {

    window().setKeyRepeatEnabled(false);
    debugEnabled = false;
    initDeferredRender();
    initView();
    gameMap.init(resources.config.rootPath(),
                 mapConfig(stateConfig("game").value<std::string>({ "map" })),
                 entityConfig("slime"), loader(), view.getSize());
    initMessageDialog();
    initInventoryDialog();
    initStatsDialog();
    player.setPosition(gameMap.getPlayerSpawn());

    gameMap.updateAudio(player.getPosition());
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

void GameState::initMessageDialog() {
    auto& dialog = message_dialog_.content();
    dialog.setFont(
        loader().getFont(stateConfig("game").value<std::string>({ "configuration", "font" })));
    dialog.setSize({ windowSize.x * 0.2f, windowSize.y * 0.15f });
    dialog.setPosition({ windowSize.x * 0.8f, windowSize.y * 0.025f });
}

void GameState::initInventoryDialog() {
    this->ui_components[inventory_dialog] = std::make_unique<InventoryDialog>(
        sf::Vector2f(0, 0),
        sf::Vector2f(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y)),
        itemLoader, player, stateConfig("inventory"), loader());
}

void GameState::initStatsDialog() {
    sf::Vector2f window_size = static_cast<sf::Vector2f>(state_config.window.getSize());
    stats_dialog_.setSize(window_size);
    stats_dialog_.setTexture(state_config.loader.getTexture(
        guiConfig("stats_dialog").value<std::string>({ "configuration", "texture" })));
    stats_dialog_.setFont(
        state_config.loader.getFont(guiConfig("stats_dialog"), { "configuration", "font" }));
    stats_dialog_.scaleByVector(sf::Vector2f{ 0.88f, 0.25f },
                                sf::Vector2f{ window_size.x * 0.06f, window_size.y * 0.70f });
    stats_dialog_.moveText({ stats_dialog_.getWidth() * 0.1f, stats_dialog_.getHeight() * 0.1f });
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
    gameMap.updateAudio(player.getPosition());
    std::cout << "GameState resumed!" << std::endl;
    handlePauseMenuResult();
}

void GameState::update(sf::Time dTime) {
    updateMousePositions(std::optional<std::reference_wrapper<sf::View>>{ view });
    updateView();
    player.update(dTime);
    for (auto& slime : gameMap.getSlimes()) {
        if (slime->isOnMap())
            slime->update(dTime);
    }
    player.setPosition(gameMap.calculatePositionAfterCollisions(player));
    checkForEnemyCollision();

    for (auto& ui_component : this->ui_components) {
        ui_component.second->update(mousePosView, mousePosWindow);
    }
    message_dialog_.update(mousePosView, mousePosWindow);

    updateCombatCooldown();

    // Updates for audio
    gameMap.updateAudio(player.getPosition(),
                        { player.getLastPosition().left, player.getLastPosition().top });
    player.setIsInZone1(gameMap.isInZone1(player.getPosition()));
}

void GameState::checkForEnemyCollision() {
    if (isCombatCooldownActive()) {
        return;
    }

    for (auto& slime : gameMap.getSlimes()) {
        if (slime->isOnMap() && slime->getGlobalBounds().intersects(player.getGlobalBounds())) {
            nextState = std::make_unique<CombatState>(resources, player, *slime);
            status = StateStatus::AddState;
            activateCombatCooldown();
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

    message_dialog_.render(renderTexture);

    // Draw renderTexture on target
    renderTexture.display();
    target.draw(renderSprite);
    if (showInventory) {
        showInventoryDialog(target);
        showStatsDialog(target);
    } else {
        hideInventoryDialog();
    }
}

void GameState::handleEvent(const sf::Event& event, sf::Time dTime) {
    (void)dTime;
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            showPauseMenu();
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

    message_dialog_.handleEvent(event);
}

void GameState::showMessage(const std::string& message) {
    auto& dialog = message_dialog_.content();
    dialog.setMessage(message);
    dialog.scaleToText();
    dialog.setShow();
    message_dialog_.restartTimer();
}

void GameState::showPauseMenu() {
    nextState =
        std::make_unique<PauseMenuState>(resources, renderTexture.getTexture(), pause_result_);
    status = StateStatus::AddState;
}

void GameState::handlePauseMenuResult() {
    switch (pause_result_.action) {
        case PauseMenuAction::Save: save(pause_result_.target_save.value()); break;
        case PauseMenuAction::Load: loadSave(pause_result_.target_save.value()); break;
        case PauseMenuAction::Quit: status = StateStatus::Finished;
        case PauseMenuAction::Continue:
        default: break;
    }
}

void GameState::interactWithItem() {
    std::vector<std::reference_wrapper<std::unique_ptr<Item>>> interactedItems;
    std::vector<std::unique_ptr<Item>>& items = gameMap.getItems();
    for (auto& item : items) {
        if (item->getSprite().getGlobalBounds().intersects(player.getGlobalBounds())) {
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
    auto buffer = resources.sfxService.getSfxBuffer(sfxName);
    if (buffer.has_value()) {
        sfx.setBuffer(buffer->get());
        sfx.play();
    }
}

void GameState::updateCombatCooldown() {
    combat_cooldown -= (isCombatCooldownActive() ? 1 : 0);
}

void GameState::activateCombatCooldown() {
    combat_cooldown = 180; // 3 seconds on 60 fps
}

bool GameState::isCombatCooldownActive() const {
    return combat_cooldown != 0;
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

void GameState::showStatsDialog(sf::RenderTarget& target) {
    stats_dialog_.setMessage(fmt::format("Level: {:d}    HP: {:d}/{:d}\n"
                                         "Exp:{:d}/{:d}  Attack: {:d}\n"
                                         "               Initiative: {:d}\n"
                                         "               Shield: {:d}",
                                         player.getLevel(), player.getCurrentHp(), player.getHp(),
                                         player.getExperience(), player.getExpUntilNextLevel(),
                                         player.getBaseAttackValue(), player.getInitiative(),
                                         player.getShieldScore()));
    stats_dialog_.render(target);
}

void GameState::hideInventoryDialog() {
    this->ui_components[inventory_dialog]->resetState();
}

void GameState::loadSave(const Save& save) {
    if (save.exists()) {
        save.load(player, "player_savedata.toml");
        save.load(gameMap, "gamemap_savedata.toml");
        showMessage(fmt::format("Loaded save '{}'", save.path().filename().string()));
    } else {
        showMessage(fmt::format("Save '{}' not found!", save.path().filename().string()));
    }
}

void GameState::save(const Save& save) {
    save.save(player, "player_savedata.toml");
    save.save(gameMap, "gamemap_savedata.toml");
    showMessage(fmt::format("Saved to '{}'", save.path().filename().string()));
}

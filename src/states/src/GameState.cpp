#include "GameState.h"
#include "CombatState.h"
#include <cmath>

#include <filesystem>

#include "CombatState.h"
#include "Slime.h"

GameState::GameState(const StateConfig& config)
    : State(config), windowSize(window().getSize()),
      gameMap(state_config.config.rootPath(),
              mapConfig(stateConfig("game").value<std::string>({ "map" }))),
      player(entityConfig("player"), loader()) {
    window().setKeyRepeatEnabled(false);

    debugEnabled = false;

    initDeferredRender();
    initView();
    gameMap.init(view.getSize());
    player.setPosition(32.f, 64.f);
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
    std::cout << "GameState resumed!" << std::endl;
}

void GameState::update(sf::Time dTime) {
    updateMousePositions(std::optional<std::reference_wrapper<sf::View>>{ view });
    updateView();
    player.update(dTime);
    player.setPosition(gameMap.calculatePositionAfterCollisions(player));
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
        } else if (event.key.code == sf::Keyboard::C) {
            std::cout << "C Pressed" << std::endl;
            nextState = std::make_unique<CombatState>(state_config, player,
                                                      Slime(entityConfig("slime"), loader()));
            status = StateStatus::AddState;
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
}

void GameState::updateView() {
    view.setCenter(std::floor(player.getPosition().x * 10) / 10,
                   std::floor(player.getPosition().y * 10) / 10);
    gameMap.updateViewGridPosition(view);
}

const Player& GameState::getPlayer() const {
    return player;
}

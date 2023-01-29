#include "Game.h"

#include <filesystem>

#include "MainMenuState.h"
#include "State.h"
#include "StateStatusEnum.h"

void Game::initWindow() {
    const config::GameWindowConfig& config = config_.windowConfig();
    window->setFramerateLimit(uint32_t(config.frame_rate_limit));
    window->setVerticalSyncEnabled(config.v_sync_enabled);
}

void Game::initStates() {
    stateStack.push(std::make_unique<MainMenuState>(state_resources_));
}

Game::Game(const std::string& config_file)
    : config_(std::filesystem::path{ config_file }), loader_(config_.rootPath()),
      window(std::make_unique<sf::RenderWindow>(
          sf::VideoMode{ uint32_t(config_.windowConfig().width),
                         uint32_t(config_.windowConfig().height) },
          config_.windowConfig().title, window_style)),
      musicService(config_.rootPath(), config_.audioConfig("music")),
      sfxService(config_.rootPath(), config_.audioConfig("sfx")), state_resources_{
          musicService, sfxService, *window, config_, loader_
      } {
    initWindow();
    initStates();
}

Game::~Game() {}

// Main game loop
void Game::run() {
    while (window->isOpen()) {
        updateDTime();
        update();
        render();
    }
}

void Game::update() {
    updateSFMLEvents();

    if (!stateStack.empty()) {
        const auto& current_state = stateStack.top();
        if (current_state->getStatus() != StateStatus::Paused) {
            current_state->update(dTime);
        }
        StateStatus status = current_state->getStatus();
        switch (status) {
            case StateStatus::Finished:
                stateStack.pop();
                if (!stateStack.empty()) {
                    stateStack.top()->resume();
                }
                break;
            case StateStatus::AddState:
                current_state->pause();
                stateStack.push(current_state->getNextState());
                break;
            default: break;
        }
    } else {
        window->close();
    }
}

// Check for SFML Events
void Game::updateSFMLEvents() {
    while (window->pollEvent(sfmlEvent)) {
        if (sfmlEvent.type == sf::Event::Closed) {
            window->close();
        } else {
            if (!stateStack.empty()) {
                stateStack.top()->handleEvent(sfmlEvent, dTime);
            }
        }
    }
}

// Update delta time
void Game::updateDTime() {
    dTime = dTimeClock.restart();
}

void Game::render() {
    window->clear();

    if (!stateStack.empty()) {
        stateStack.top()->render(*window);
    }

    window->display();
}

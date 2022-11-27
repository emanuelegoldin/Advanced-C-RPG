#include "Game.h"

#include <filesystem>

#include "MainMenuState.h"
#include "State.h"
#include "StateStatusEnum.h"

void Game::initWindow() {
    const config::GameWindowConfig& config = config_.windowConfig();
    this->window->setFramerateLimit(config.frame_rate_limit);
    this->window->setVerticalSyncEnabled(config.v_sync_enabled);
}

void Game::initStates() {
    this->stateStack.push(std::make_unique<MainMenuState>(state_config_));
}

Game::Game(const std::string& config_file)
    : config_(std::filesystem::path{ config_file }), loader_(config_.rootPath()),
      window(std::make_unique<sf::RenderWindow>(
          sf::VideoMode{ uint32_t(config_.windowConfig().width),
                         uint32_t(config_.windowConfig().height) },
          config_.windowConfig().title)),
      state_config_{ *window, config_, loader_ } {
    this->initWindow();
    this->initStates();
}

Game::~Game() {}

// Main game loop
void Game::run() {
    while (this->window->isOpen()) {
        this->updateDTime();
        this->update();
        this->render();
    }
}

void Game::update() {
    this->updateSFMLEvents();

    if (!this->stateStack.empty()) {
        const auto& current_state = stateStack.top();
        if (current_state->getStatus() != StateStatus::Paused) {
            current_state->update(this->dTime);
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
        this->window->close();
    }
}

// Check for SFML Events
void Game::updateSFMLEvents() {
    while (this->window->pollEvent(this->sfmlEvent)) {
        if (this->sfmlEvent.type == sf::Event::Closed) {
            this->window->close();
        } else {
            if (!this->stateStack.empty()) {
                this->stateStack.top()->handleEvent(this->sfmlEvent, this->dTime);
            }
        }
    }
}

// Update delta time
void Game::updateDTime() {
    this->dTime = this->dTimeClock.restart();
}

void Game::render() {
    this->window->clear();

    if (!this->stateStack.empty()) {
        this->stateStack.top()->render(*this->window);
    }

    this->window->display();
}

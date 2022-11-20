#include "Game.h"

#include <filesystem>

#include "MainMenuState.h"
#include "State.h"
#include "StateStatus.h"

void Game::initWindow() {
    const config::GameWindowConfig& config = config_.windowConfig();
    sf::VideoMode window_bounds(config.width, config.height);
    this->window = std::make_unique<sf::RenderWindow>(window_bounds, config.title);
    this->window->setFramerateLimit(config.frame_rate_limit);
    this->window->setVerticalSyncEnabled(config.v_sync_enabled);
}

void Game::initStates() {
    this->stateStack.push(std::make_unique<MainMenuState>(
        StateConfig{ .window = *window, .config = config_, .loader = loader_ }));
}

Game::Game(const std::string& config_file)
    : config_(std::filesystem::path{ config_file }), loader_(config_.rootPath()) {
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
        StateStatus status = current_state->getStatus();
        switch (status) {
            case StateStatus::Finished: stateStack.pop(); break;
            case StateStatus::AddState: stateStack.push(current_state->getNextState()); break;
            default: break;
        }

        this->stateStack.top()->update(this->dTime);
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
    this->dTime = this->dTimeClock.restart().asSeconds();
}

void Game::render() {
    this->window->clear();

    if (!this->stateStack.empty()) {
        this->stateStack.top()->render(*this->window);
    }

    this->window->display();
}

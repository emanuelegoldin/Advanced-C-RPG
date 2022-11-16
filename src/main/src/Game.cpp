#include "Game.h"

#include <filesystem>

void Game::initWindow() {
    const config::GameWindowConfig& config = config_.windowConfig();
    sf::VideoMode window_bounds(config.width, config.height);
    this->window = std::make_unique<sf::RenderWindow>(window_bounds, config.title);
    this->window->setFramerateLimit(config.frame_rate_limit);
    this->window->setVerticalSyncEnabled(config.v_sync_enabled);
}

void Game::initStates() {
    this->statesStack = std::make_unique<std::stack<std::unique_ptr<State>>>();
    this->statesStack->push(
        std::make_unique<GameState>(*this->window, *this->statesStack, config_));
    this->statesStack->push(std::make_unique<CombatState>(*this->window, *this->statesStack,
                                                          config_, this->player, Slime()));
    // this->statesVector->push_back(std::make_unique<CombatMenuState>(*this->window,
    // *this->statesVector));
}

Game::Game(const std::string& config_file) : config_(std::filesystem::path{ config_file }) {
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

    if (!this->statesStack->empty()) {
        this->statesStack->top()->update(this->dTime);
    }
}

// Check for SFML Events
void Game::updateSFMLEvents() {
    while (this->window->pollEvent(this->sfmlEvent)) {
        if (this->sfmlEvent.type == sf::Event::Closed) {
            this->window->close();
        } else {
            if (!this->statesStack->empty()) {
                this->statesStack->top()->handleEvent(this->sfmlEvent, this->dTime);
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

    if (!this->statesStack->empty()) {
        this->statesStack->top()->render(*this->window);
    }

    this->window->display();
}

#include "Game.h"

#include <filesystem>

#include "StateStatus.h"

void Game::initWindow() {
    const config::GameWindowConfig& config = config_.windowConfig();
    sf::VideoMode window_bounds(config.width, config.height);
    this->window = std::make_unique<sf::RenderWindow>(window_bounds, config.title);
    this->window->setFramerateLimit(config.frame_rate_limit);
    this->window->setVerticalSyncEnabled(config.v_sync_enabled);
}

void Game::initStates() {
    statesStack.push(std::make_unique<GameState>(StateConfig{ *this->window, config_, loader_ }));
    statesStack.push(std::make_unique<CombatState>(StateConfig{ *this->window, config_, loader_ },
                                                   this->player, Slime()));
    // this->statesVector->push_back(std::make_unique<CombatMenuState>(*this->window,
    // *this->statesVector));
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

        updateStateStack();
    }
}

void Game::update() {
    this->updateSFMLEvents();

    if (!statesStack.empty()) {
        statesStack.top()->update(this->dTime);
    }
}

// Check for SFML Events
void Game::updateSFMLEvents() {
    while (this->window->pollEvent(this->sfmlEvent)) {
        if (this->sfmlEvent.type == sf::Event::Closed) {
            this->window->close();
        } else {
            if (!statesStack.empty()) {
                statesStack.top()->handleEvent(this->sfmlEvent, this->dTime);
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

    if (!statesStack.empty()) {
        statesStack.top()->render(*this->window);
    }

    this->window->display();
}

void Game::updateStateStack() {
    const auto& current_state = statesStack.top();
    switch (current_state->status()) {
        case StateStatus::POP: statesStack.pop(); break;
        case StateStatus::PUSH: statesStack.push(current_state->nextState()); break;
        case StateStatus::POP_AND_PUSH: {
            std::unique_ptr<State> next_state = current_state->nextState();
            statesStack.pop();
            statesStack.push(std::move(next_state));
            break;
        }
        case StateStatus::RUNNING:
        default: break;
    }
}

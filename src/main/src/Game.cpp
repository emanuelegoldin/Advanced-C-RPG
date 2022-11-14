#include "Game.h"

#include "ResourcePath.h"
#include "MainMenuState.h"

void Game::initWindow()
{
    sf::VideoMode window_bounds(800, 600);
    unsigned int frame_rate_limit = 120;
    bool v_sync_enabled = false;

    const ResourcePath window_config_path("config/window.ini");
    std::ifstream file_stream(window_config_path.path());
    if (file_stream.is_open())
    {
        file_stream >> window_bounds.width;
        file_stream >> window_bounds.height;
        file_stream >> frame_rate_limit;
        file_stream >> v_sync_enabled;
        file_stream.close();
    }

    this->window = std::make_unique<sf::RenderWindow>(window_bounds, "RPG Test");
    this->window->setFramerateLimit(frame_rate_limit);
    this->window->setVerticalSyncEnabled(v_sync_enabled);
}

void Game::initStates()
{
    //this->stateStack.push(std::make_unique<MainMenuState>(*this->window));
    this->stateStack.push(std::make_unique<GameState>(*this->window));
    this->stateStack.push(std::make_unique<CombatState>(*this->window, this->player, Slime()));
}

Game::Game()
{
    this->initWindow();
    this->initStates();
}

Game::~Game()
{
}

// Main game loop
void Game::run()
{
    while (this->window->isOpen())
    {
        this->updateDTime();
        this->update();
        this->render();
    }
}

void Game::update()
{
    this->updateSFMLEvents();

    if (!this->stateStack.empty())
    {
        const auto& current_state = stateStack.top();
        StateStatus status = current_state->getStatus();
        switch (status) {
            case StateStatus::Finished: stateStack.pop(); break;
            case StateStatus::AddState: stateStack.push(current_state->getNextState()); break;
            default: break;
        }
        this->stateStack.top()->update(this->dTime);
    } else {
        this->window->close();
    }
}


// Check for SFML Events
void Game::updateSFMLEvents()
{
    while (this->window->pollEvent(this->sfmlEvent))
    {
        if (this->sfmlEvent.type == sf::Event::Closed)
        {
            this->window->close();
        }
        else
        {
            if (!this->stateStack.empty())
            {
                this->stateStack.top()->handleEvent(this->sfmlEvent, this->dTime);
            }
        }
    }
}


// Update delta time
void Game::updateDTime()
{
    this->dTime = this->dTimeClock.restart().asSeconds();
}

void Game::render()
{
    this->window->clear();

    if (!this->stateStack.empty())
    {
        this->stateStack.top()->render(*this->window);
    }

    this->window->display();
}

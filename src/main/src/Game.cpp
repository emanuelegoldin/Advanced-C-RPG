#include "Game.h"

#include "ResourcePath.h"

void Game::initWindow()
{
    sf::VideoMode window_bounds(800, 600);
    unsigned int framrate_limit = 120;
    bool v_sync_enabled = false;

    const ResourcePath window_config_path("config/window.ini");
    std::ifstream file_stream(window_config_path.path());
    if (file_stream.is_open())
    {
        file_stream >> window_bounds.width;
        file_stream >> window_bounds.height;
        file_stream >> framrate_limit;
        file_stream >> v_sync_enabled;
        file_stream.close();
    }

    this->window = std::make_unique<sf::RenderWindow>(window_bounds, "RPG Test");
    this->window->setFramerateLimit(framrate_limit);
    this->window->setVerticalSyncEnabled(v_sync_enabled);
}

void Game::initStates()
{
    this->statesVector = std::make_unique<std::vector<std::unique_ptr<State>>>();
    this->statesVector->emplace_back(std::make_unique<GameState>(*this->window, *this->statesVector));
    this->statesVector->emplace_back(std::make_unique<CombatState>(*this->window, *this->statesVector));
    //this->statesVector->push_back(std::make_unique<CombatMenuState>(*this->window, *this->statesVector));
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

    if (!this->statesVector->empty())
    {
        this->statesVector->back()->update(this->dTime);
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
            if (!this->statesVector->empty())
            {
                this->statesVector->back()->handleEvent(this->sfmlEvent, this->dTime);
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

    if (!this->statesVector->empty())
    {
        for (auto&& state : *this->statesVector){
            state->render(*this->window);
        }
    }

    this->window->display();
}

#include "Game.h"

void Game::initWindow()
{
    sf::VideoMode window_bounds(800, 600);
    unsigned int framrate_limit = 120;
    bool v_sync_enabled = false;

    std::ifstream file_stream("config/window.ini");
    if (file_stream.is_open())
    {
        file_stream >> window_bounds.width;
        file_stream >> window_bounds.height;
        file_stream >> framrate_limit;
        file_stream >> v_sync_enabled;
        file_stream.close();
    }

    this->window = new sf::RenderWindow(window_bounds, "RPG Test");
    this->window->setFramerateLimit(framrate_limit);
    this->window->setVerticalSyncEnabled(v_sync_enabled);
}

void Game::initStates()
{
    //this->stateStack.push(new GameState(this->window));
    this->stateStack.push(new MainMenuState(this->window));
}

Game::Game()
{
    this->initWindow();
    this->initStates();
}

Game::~Game()
{
	delete this->window;

    while (!this->stateStack.empty())
    {
        delete this->stateStack.top();
        this->stateStack.pop();
    }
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
        this->stateStack.top()->update(this->dTime);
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
        this->stateStack.top()->render(this->window);
    }

    this->window->display();
}


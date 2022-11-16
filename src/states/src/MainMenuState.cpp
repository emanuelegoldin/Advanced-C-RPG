#include "MainMenuState.h"

MainMenuState::MainMenuState(sf::RenderWindow& window, statesStackRef statesStack,
                             const config::GameConfig& config)
    : State(window, statesStack, config),
      font(config.stateConfig("main_menu").value<std::string_view>({ "font" })),
      startButton(sf::Vector2f(200.f, 200.f), sf::Vector2f(150.f, 50.f), "New Game", this->font,
                  sf::Color(70, 70, 70, 200), sf::Color(150, 150, 150, 255),
                  sf::Color(20, 20, 20, 200)) {
    this->isPaused = false;
    window.setKeyRepeatEnabled(false);
    this->background.setSize(sf::Vector2f(window.getSize()));
    this->background.setFillColor(sf::Color::White);
}

MainMenuState::~MainMenuState() {}

void MainMenuState::pause() {
    this->isPaused = true;
    this->background.setFillColor(sf::Color::Green);
    std::cout << "MainMenuState paused!" << std::endl;
}

void MainMenuState::resume() {
    this->isPaused = false;
    this->background.setFillColor(sf::Color::White);
    std::cout << "MainMenuState resumed!" << std::endl;
    this->statesStack.push(std::make_unique<GameState>(this->window, this->statesStack, config));
}

void MainMenuState::update(const float& dTime) {
    (void)dTime;
    updateMousePositions(std::nullopt);
    startButton.update(this->mousePosView);
}

void MainMenuState::render(sf::RenderTarget& target) {
    target.draw(this->background);
    startButton.render(target);
}

void MainMenuState::handleEvent(const sf::Event& event, const float& dTime) {
    (void)dTime;
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
        if (!this->isPaused) {
            this->pause();
        } else {
            this->resume();
        }
    }
}

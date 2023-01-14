#include "MainMenuState.h"

#include "Button.h"
#include "GameState.h"

MainMenuState::MainMenuState(const StateConfig& config) : State(config) {
    window().setKeyRepeatEnabled(false);
    this->background.setSize(sf::Vector2f(window().getSize()));
    this->background.setFillColor(sf::Color::White);
    this->initButtons();
}

MainMenuState::~MainMenuState() = default;

void MainMenuState::pause() {
    this->status = StateStatus::Paused;
    this->background.setFillColor(sf::Color::Green);
    std::cout << "MainMenuState paused!" << std::endl;
}

void MainMenuState::resume() {
    this->status = StateStatus::Running;
    this->background.setFillColor(sf::Color::White);
    std::cout << "MainMenuState resumed!" << std::endl;
}

void MainMenuState::update(sf::Time dTime) {
    (void)dTime;
    this->updateMousePositions(std::nullopt);
    this->handleButtonPress();
}

void MainMenuState::render(sf::RenderTarget& target) {
    target.draw(this->background);
    for (auto& ui_component : this->ui_components) {
        ui_component.second->renderSelfAndChildren(target);
    }
}

void MainMenuState::handleEvent(const sf::Event& event, sf::Time dTime) {
    (void)dTime;
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
        if (this->status != StateStatus::Paused) {
            this->pause();
        } else {
            this->resume();
        }
    }
    this->updateButtonStates();
}

void MainMenuState::initButtons() {
    auto baseBtnColor = sf::Color(70, 70, 70, 200);
    auto hoverBtnColor = sf::Color(150, 150, 150, 255);
    auto activeBtnColor = sf::Color(20, 20, 20, 200);
    const sf::Font& font =
        loader().getFont(stateConfig("main_menu").value<std::string>({ "font" }));

    this->ui_components[start_button_id] =
        std::make_unique<Button>(sf::Vector2f(200.f, 200.f), sf::Vector2f(150.f, 50.f), "New Game",
                                 font, baseBtnColor, hoverBtnColor, activeBtnColor);
    this->ui_components[continue_buttion_id] =
        std::make_unique<Button>(sf::Vector2f(300.f, 300.f), sf::Vector2f(150.f, 50.f), "Continue",
                                 font, baseBtnColor, hoverBtnColor, activeBtnColor);
    this->ui_components[quit_button_id] =
        std::make_unique<Button>(sf::Vector2f(400.f, 200.f), sf::Vector2f(150.f, 50.f), "Quit",
                                 font, baseBtnColor, hoverBtnColor, activeBtnColor);
}

void MainMenuState::updateButtonStates() {
    for (auto& ui_component : this->ui_components) {
        ui_component.second->update(mousePosView, mousePosWindow);
    }
}

void MainMenuState::handleButtonPress() {
    auto& start_button = ui_components[start_button_id];
    auto& quit_button = ui_components[quit_button_id];
    auto& continue_button = ui_components[continue_buttion_id];

    if (start_button != nullptr && start_button->isActive()) {
        nextState = std::make_unique<GameState>(state_config);
        status = StateStatus::AddState;
        start_button->resetState();
    } else if (quit_button != nullptr && quit_button->isActive()) {
        this->status = StateStatus::Finished;
    } else if (continue_button != nullptr && continue_button->isActive()) {
        std::unique_ptr<GameState> game_state = std::make_unique<GameState>(state_config);
        game_state->loadSave();
        nextState = std::move(game_state);
        status = StateStatus::AddState;
        continue_button->resetState();
    }
}

#include "GameOverState.h"
#include "Button.h"
#include "DialogBox.h"
#include "SaveSelectionState.h"

void GameOverState::initUiComponent() {
    const sf::Font& font =
        loader().getFont(stateConfig(game_over_config_file).value<std::string>({ "font" }));
    initButtons(font);

    game_over_text_.setOutlineThickness(5);
    game_over_text_.setOutlineColor(sf::Color::Black);
    game_over_text_.setPosition(
        { window().getSize().x * 0.5f - game_over_text_.getGlobalBounds().width * 0.5f,
          window().getSize().y * 0.1f });
}

void GameOverState::initButtons(const sf::Font& font) {
    std::vector<std::reference_wrapper<const std::string>> button_ids{ load_button_id,
                                                                       quit_button_id };
    std::vector<std::string> button_names{ "Load", "Quit" };

    const uint32_t button_count = button_ids.size();

    auto baseBtnColor = sf::Color::White;
    auto hoverBtnColor = sf::Color::White;
    auto activeBtnColor = sf::Color::White;

    auto& activeBtnTexture = loader().getTexture(
        stateConfig(game_over_config_file).value<std::string>({ "button_pressed" }));
    auto& hoverBtnTexture = loader().getTexture(
        stateConfig(game_over_config_file).value<std::string>({ "button_hover" }));
    auto& baseBtnTexture = loader().getTexture(
        stateConfig(game_over_config_file).value<std::string>({ "button_unpressed" }));

    sf::Vector2f button_size =
        stateConfig(game_over_config_file).value<sf::Vector2f>({ "button_size" });
    float vertical_spacing =
        (window().getSize().y - button_count * button_size.y) / (button_count + 1);
    float horizontal_indent = window().getSize().x / 2.0f - button_size.x / 2.0f;

    for (size_t i = 0; i < button_ids.size(); ++i) {
        const std::string& id = button_ids[i];
        const std::string& name = button_names[i];

        sf::Vector2f pos{ horizontal_indent,
                          vertical_spacing + i * (button_size.y + vertical_spacing) };

        ui_components_[id] = std::make_unique<Button>(pos, button_size, name, font, baseBtnColor,
                                                      hoverBtnColor, activeBtnColor, baseBtnTexture,
                                                      hoverBtnTexture, activeBtnTexture);
    }
}

GameOverState::GameOverState(const StateResources& resources, sf::Sprite playerSprite,
                             const sf::Texture& background, PauseMenuResult& result)
    : State(resources), player_sprite_(playerSprite), result_(result),
      background_(static_cast<sf::Vector2f>(resources.window.getSize())), game_over_text_{
          "Game Over",
          loader().getFont(stateConfig(game_over_config_file).value<std::string>({ "font" })), 50
      } {
    initUiComponent();
    background_.setTexture(&background);
    background_.setFillColor(background_color);

    player_sprite_.setPosition(
        { window().getSize().x * 0.5f - player_sprite_.getGlobalBounds().width * 0.5f,
          window().getSize().y * 0.8f });
}

void GameOverState::pause() {
    status = StateStatus::Paused;
}

void GameOverState::resume() {
    status = StateStatus::Running;
    // Whenever SaveSelectionState ends, GameOverState just has to pass the result to the
    // previous state on the stack.
    if (result_.target_save.has_value())
        status = StateStatus::Finished;
}

void GameOverState::update([[maybe_unused]] sf::Time dTime) {
    updateMousePositions(std::nullopt);

    for (auto& ui_component : this->ui_components_) {
        ui_component.second->update(mousePosView, mousePosWindow);
    }
}

void GameOverState::render(sf::RenderTarget& target) {
    for (auto& component : ui_components_) {
        // No nested component ==> render()
        component.second->render(target);
    }
    target.draw(player_sprite_);
    target.draw(game_over_text_);
}

void GameOverState::handleEvent(const sf::Event& event, [[maybe_unused]] sf::Time dTime) {
    for (auto& component : ui_components_) {
        component.second->handleEvent(event);
    }

    handleButtonPress();
}

void GameOverState::handleButtonPress() {
    auto& load_button = ui_components_[load_button_id];
    auto& quit_button = ui_components_[quit_button_id];

    if (load_button->isActive()) {
        selectSave();
        load_button->resetState();
    } else if (quit_button->isActive()) {
        quitGame();
        quit_button->resetState();
    }
}

void GameOverState::selectSave() {
    status = StateStatus::AddState;
    result_.action = PauseMenuAction::Load;
    SaveSelectionBackground background{ .texture = *background_.getTexture(),
                                        .fill_color = background_.getFillColor() };

    nextState = std::make_unique<SaveSelectionState>(resources, background, result_.target_save,
                                                     SaveSelectionState::SelectionMode::Load);
}

void GameOverState::quitGame() {
    status = StateStatus::Finished;
    result_.action = PauseMenuAction::Quit;
}
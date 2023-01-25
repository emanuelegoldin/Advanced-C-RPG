#include "GameOverState.h"
#include "Button.h"
#include "DialogBox.h"
#include "SaveSelectionState.h"

void GameOverState::initUiComponent() {
    const sf::Font& font =
        loader().getFont(stateConfig(game_over_config_file).value<std::string>({ "font" }));
    initButtons(font);
    initDialog(font);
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

// TODO: dialog does not show any text.
void GameOverState::initDialog(const sf::Font& font) {
    auto& dialogTexture = loader().getTexture(
        guiConfig(dialog_config_file).value<std::string>({ "configuration", "dialog_texture" }));

    auto dialog = DialogBox(static_cast<sf::Vector2f>(window().getSize()), font,
                            guiConfig(dialog_config_file));
    dialog.setTexture(dialogTexture);
    // Leveraging move constructor to set texture & put it in ui_components_.
    ui_components_[game_over_dialog] = std::make_unique<DialogBox>(DialogBox{ std::move(dialog) });
}

GameOverState::GameOverState(const StateResources& resources, const Player& player,
                             const sf::Texture& background, PauseMenuResult& result)
    : State(resources), player_(player), result_(result),
      background_(static_cast<sf::Vector2f>(resources.window.getSize())) {
    initUiComponent();
    background_.setTexture(&background);
    background_.setFillColor(background_color);
}

void GameOverState::pause() {
    status = StateStatus::Paused;
}

void GameOverState::resume() {
    // Whenever SaveSelectionState ends, GameOverState just has to pass the result to the
    // previous state on the stack.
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
    player_.render(target);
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
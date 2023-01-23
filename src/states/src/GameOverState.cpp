#include "GameOverState.h"
#include "Button.h"
#include "DialogBox.h"

void GameOverState::initUiComponent() {
    const sf::Font& font =
        loader().getFont(stateConfig(game_over_config_file).value<std::string>({ "font" }));
    initButtons(font);
    initDialog(font);
}

void GameOverState::initButtons(const sf::Font& font) {
    std::vector<std::reference_wrapper<const std::string>> button_ids{ load_button, quit_button };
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

void GameOverState::initDialog(const sf::Font& font) {
    auto& dialogTexture = loader().getTexture(
        stateConfig(game_over_config_file).value<std::string>({ "dialog_texture" }));

    auto dialog = DialogBox(static_cast<sf::Vector2f>(window().getSize()), font,
                            guiConfig(dialog_config_file));
    dialog.setTexture(dialogTexture);
    // Leveraging move constructor to set texture & put it in ui_components_.
    ui_components_[game_over_dialog] = std::make_unique<DialogBox>(dialog);
}

GameOverState::GameOverState(const StateResources& resources, const Player& player,
                             GameOverResult& result)
    : State(resources), player_(player), result_(result) {}

void GameOverState::pause() {
    State::pause();
}

void GameOverState::resume() {
    State::resume();
}

void GameOverState::update([[maybe_unused]] sf::Time dTime) {}

void GameOverState::render(sf::RenderTarget& target) {
    for (auto& component : ui_components_) {
        // No nested component ==> render()
        component.second->render(target);
    }
    player_.render(target);
}

void GameOverState::handleEvent(const sf::Event& event, sf::Time dTime) {}
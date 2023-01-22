#include "PauseMenuState.h"

#include "Button.h"

#include "SaveSelectionState.h"

PauseMenuState::PauseMenuState(const StateResources& resources, const sf::Texture& background,
                               PauseMenuResult& result)
    : State(resources), background_{ static_cast<sf::Vector2f>(resources.window.getSize()) }, result_{
          result
      } {
    background_.setTexture(&background);
    background_.setFillColor(background_color);
    resetResult();
    initButtons();
}

void PauseMenuState::update([[maybe_unused]] sf::Time dTime) {
    if (shouldClose()) {
        closeMenu();
    }

    updateMousePositions(std::nullopt);

    for (auto& ui_component : this->ui_components_) {
        ui_component.second->update(mousePosView, mousePosWindow);
    }
}

void PauseMenuState::render(sf::RenderTarget& target) {
    target.draw(background_);

    for (auto& component : ui_components_) {
        component.second->renderSelfAndChildren(target);
    }
}

void PauseMenuState::handleEvent(const sf::Event& event, [[maybe_unused]] sf::Time dTime) {
    if (event.type == sf::Event::EventType::KeyPressed) {
        if (event.key.code == sf::Keyboard::Key::Escape) {
            closeMenu();
            return;
        }
    }

    for (auto& component : ui_components_) {
        component.second->handleEvent(event);
    }

    handleButtonPress();
}

void PauseMenuState::pause() {
    status = StateStatus::Paused;
}

void PauseMenuState::resume() {
    status = StateStatus::Running;
}

void PauseMenuState::handleButtonPress() {
    auto& continue_button = ui_components_[continue_button_id];
    auto& save_button = ui_components_[save_button_id];
    auto& load_button = ui_components_[load_button_id];
    auto& quit_button = ui_components_[quit_button_id];

    if (continue_button->isActive()) {
        continueGame();
        continue_button->resetState();
    } else if (save_button->isActive()) {
        selectSave(PauseMenuAction::Save);
        save_button->resetState();
    } else if (load_button->isActive()) {
        selectSave(PauseMenuAction::Load);
        load_button->resetState();
    } else if (quit_button->isActive()) {
        quitGame();
        quit_button->resetState();
    }
}

void PauseMenuState::continueGame() {
    status = StateStatus::Finished;
    result_.action = PauseMenuAction::Continue;
}

void PauseMenuState::selectSave(PauseMenuAction action) {
    status = StateStatus::AddState;
    result_.action = PauseMenuAction::Save;
    SaveSelectionState::SelectionMode mode = SaveSelectionState::SelectionMode::Save;

    if (action == PauseMenuAction::Load) {
        result_.action = PauseMenuAction::Load;
        mode = SaveSelectionState::SelectionMode::Load;
    }

    SaveSelectionBackground background{ .texture = *background_.getTexture(),
                                        .fill_color = background_.getFillColor() };

    nextState =
        std::make_unique<SaveSelectionState>(resources, background, result_.target_save, mode);
}

void PauseMenuState::quitGame() {
    status = StateStatus::Finished;
    result_.action = PauseMenuAction::Quit;
}

bool PauseMenuState::shouldClose() const {
    return status == StateStatus::Finished ||
           (result_.action == PauseMenuAction::Load && result_.target_save.has_value()) ||
           (result_.action == PauseMenuAction::Save && result_.target_save.has_value());
}

void PauseMenuState::closeMenu() {
    status = StateStatus::Finished;
}

void PauseMenuState::resetResult() {
    result_.action = PauseMenuAction::Continue;
    result_.target_save.reset();
}

void PauseMenuState::initButtons() {
    std::vector<std::reference_wrapper<const std::string>> button_ids{
        continue_button_id, save_button_id, load_button_id, quit_button_id
    };
    std::vector<std::string> button_names{ "Continue", "Save", "Load", "Quit" };

    const uint32_t button_count = button_ids.size();

    auto baseBtnColor = sf::Color::White;
    auto hoverBtnColor = sf::Color::White;
    auto activeBtnColor = sf::Color::White;

    auto& activeBtnTexture =
        loader().getTexture(stateConfig("pause_menu").value<std::string>({ "button_pressed" }));
    auto& hoverBtnTexture =
        loader().getTexture(stateConfig("pause_menu").value<std::string>({ "button_hover" }));
    auto& baseBtnTexture =
        loader().getTexture(stateConfig("pause_menu").value<std::string>({ "button_unpressed" }));

    const sf::Font& font =
        loader().getFont(stateConfig("pause_menu").value<std::string>({ "font" }));

    sf::Vector2f button_size = stateConfig("pause_menu").value<sf::Vector2f>({ "button_size" });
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

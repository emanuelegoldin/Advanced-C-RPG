#include "MenuState.h"

MenuState::MenuState(const StateResources& resources) : State(resources) {}

void MenuState::pause() {
    status = StateStatus::Paused;
}

void MenuState::resume() {
    status = StateStatus::Running;
}

void MenuState::render(sf::RenderTarget& target) {
    std::for_each(ui_components_.begin(), ui_components_.end(),
                  [&t = target](auto& component) { component.second->render(t); });
}

void MenuState::update([[maybe_unused]] sf::Time dTime) {
    updateMousePositions(std::nullopt);
    std::for_each(ui_components_.begin(), ui_components_.end(),
                  [mouseV = mousePosView, mouseW = mousePosWindow](auto& component) {
                      component.second->update(mouseV, mouseW);
                  });
}

void MenuState::handleEvent(const sf::Event& event, [[maybe_unused]] sf::Time dTime) {
    std::for_each(ui_components_.begin(), ui_components_.end(),
                  [&e = event](auto& component) { component.second->handleEvent(e); });
}
#include "DialogState.h"

DialogState::DialogState(const StateConfig& config, const std::string& text)
    : State(config), font(config.config.stateConfig("dialog").value<std::string>({ "font" })),
      dialog({ text,
               { window().getSize().x * 0.9f, window().getSize().y * 0.25f },
               { window().getSize().x * 0.05f, window().getSize().y * 0.75f },
               this->font }),
      should_exit_(false) {}

DialogState::~DialogState() {}

void DialogState::update([[maybe_unused]] const float& dTime) {}

void DialogState::render(sf::RenderTarget& target) {
    this->dialog.render(target);
}

void DialogState::handleEvent(const sf::Event& event, [[maybe_unused]] const float& dTime) {
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
        should_exit_ = true;
    }
}

StateStatus DialogState::status() const {
    return (should_exit_) ? StateStatus::POP : StateStatus::RUNNING;
}

std::unique_ptr<State> DialogState::nextState() const {
    return std::unique_ptr<State>();
}

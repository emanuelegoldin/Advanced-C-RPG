#include "DialogState.h"

DialogState::DialogState(const StateConfig& config, const AudioServices& audioServices,
                         const std::string& text)
    : State(config, audioServices),
      dialog({ text,
               { window().getSize().x * 0.9f, window().getSize().y * 0.25f },
               { window().getSize().x * 0.05f, window().getSize().y * 0.75f },
               loader().getFont(stateConfig("dialog"), { "font" }) }) {}

DialogState::~DialogState() {}

void DialogState::update([[maybe_unused]] sf::Time dTime) {}

void DialogState::render(sf::RenderTarget& target) {
    this->dialog.render(target);
}

void DialogState::handleEvent(const sf::Event& event, [[maybe_unused]] sf::Time dTime) {
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
        status = StateStatus::Finished;
    }
}

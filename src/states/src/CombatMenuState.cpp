#include "CombatMenuState.h"
#include "DialogState.h"

void CombatMenuState::initMenu() {
    const sf::Font& font =
        state_config.loader.getFont(state_config.config.stateConfig("combat_menu"), { "font" });
    this->menuItems.addItem({ "Fight", font });
    this->menuItems.addItem({ "Run", font });
}

CombatMenuState::CombatMenuState(const StateConfig& config)
    : State(config), menuItems(static_cast<sf::Vector2f>(window().getSize()), 1, 2) {
    window().setKeyRepeatEnabled(false);
    this->initMenu();
}

CombatMenuState::~CombatMenuState() {}
void CombatMenuState::updateMousePositions() {}

CombatState::Action CombatMenuState::getAction() const {
    return action_;
}

void CombatMenuState::update([[maybe_unused]] const float& dTime) {}

void CombatMenuState::render(sf::RenderTarget& target) {
    this->menuItems.render(target);
}
void CombatMenuState::handleEvent(const sf::Event& event, [[maybe_unused]] const float& dTime) {
    action_ = CombatState::Action::NONE;
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::A) {
            this->menuItems.moveCursorLeft();
        } else if (event.key.code == sf::Keyboard::D) {
            this->menuItems.moveCursorRight();
        } else if (event.key.code == sf::Keyboard::Enter) {
            action_ = (menuItems.getCurrentSelectedItem() == 0) ? CombatState::Action::FIGHT
                                                                : CombatState::Action::RUN;
        }
    }
}

StateStatus CombatMenuState::status() const {
    return StateStatus::RUNNING;
}

std::unique_ptr<State> CombatMenuState::nextState() const {
    return std::unique_ptr<State>();
}

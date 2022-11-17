#include "CombatMenuState.h"
#include "DialogState.h"

void CombatMenuState::initMenu() {
    this->menuItems.addItem({ "Fight", this->font.font() });
    this->menuItems.addItem({ "Run", this->font.font() });
}

CombatMenuState::CombatMenuState(sf::RenderWindow& window, const config::GameConfig& config)
    : State(window, config), font(config.stateConfig("combat_menu").value<std::string>({ "font" })),
      menuItems(static_cast<sf::Vector2f>(window.getSize()), 1, 2) {
    window.setKeyRepeatEnabled(false);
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

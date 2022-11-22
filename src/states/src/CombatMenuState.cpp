#include "CombatMenuState.h"
#include "DialogState.h"

void CombatMenuState::initMenu() {
    const sf::Font& font =
        state_config.loader.getFont(state_config.config.stateConfig("combat_menu"), { "font" });
    this->menuItems.addItem({ "Fight", font });
    this->menuItems.addItem({ "Run", font });
}

CombatMenuState::CombatMenuState(const StateConfig& config, Player& player, Slime& slime)
    : State(config), menuItems(static_cast<sf::Vector2f>(window().getSize()), 1, 2),
      player_(player), slime_(slime), close_menu_(false) {
    window().setKeyRepeatEnabled(false);
    this->initMenu();
}

CombatMenuState::~CombatMenuState() {}

void CombatMenuState::updateMousePositions() {}

void CombatMenuState::update([[maybe_unused]] sf::Time dTime) {}

void CombatMenuState::render(sf::RenderTarget& target) {
    this->menuItems.render(target);
}
void CombatMenuState::handleEvent(const sf::Event& event, [[maybe_unused]] sf::Time dTime) {
    Action action = Action::NONE;
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::A) {
            this->menuItems.moveCursorLeft();
        } else if (event.key.code == sf::Keyboard::D) {
            this->menuItems.moveCursorRight();
        } else if (event.key.code == sf::Keyboard::Enter) {
            action = (menuItems.getCurrentSelectedItem() == 0) ? Action::FIGHT : Action::RUN;
        }
    }

    performAction(action);
}

void CombatMenuState::performAction(Action action) {
    status = (close_menu_) ? StateStatus::Finished : StateStatus::Running;
    if (status != StateStatus::Finished) {
        if (action == Action::FIGHT) {
            status = StateStatus::AddState;
            if (slime_.hp == 0 || --slime_.hp == 0) {
                nextState = std::make_unique<DialogState>(state_config, "You defeated the enemy!");
                close_menu_ = true;
            } else {
                nextState = std::make_unique<DialogState>(
                    state_config, "The enemy still has " + std::to_string(slime_.hp) + " hp");
            }
        } else if (action == Action::RUN) {
            status = StateStatus::AddState;
            nextState = std::make_unique<DialogState>(state_config, "You f****** coward...");
            close_menu_ = true;
        }
    }
}

StateStatus CombatMenuState::getStatus() {
    return status;
}

void CombatMenuState::pause() {
    status = StateStatus::Paused;
}

void CombatMenuState::resume() {
    status = StateStatus::Running;
}

#include "CombatMenuState.h"

#include <array>

#include "DialogState.h"

bool handleOtherKeys(const sf::Event::KeyEvent& event) {
    static uint32_t key_sequence_index = 0;
    constexpr std::array<sf::Keyboard::Key, 10> key_sequence{
        sf::Keyboard::Up,   sf::Keyboard::Up,    sf::Keyboard::Down, sf::Keyboard::Down,
        sf::Keyboard::Left, sf::Keyboard::Right, sf::Keyboard::Left, sf::Keyboard::Right,
        sf::Keyboard::B,    sf::Keyboard::A
    };

    if (event.code == key_sequence[key_sequence_index]) {
        if (++key_sequence_index == key_sequence.size()) {
            key_sequence_index = 0;
            return true;
        }
    } else {
        key_sequence_index = 0;
    }

    return false;
}

void CombatMenuState::initMenu() {
    const sf::Font& font = loader().getFont(stateConfig("combat_menu"), { "font" });
    this->menu_items_.addItem({ "Fight", font });
    this->menu_items_.addItem({ "Run", font });
}

CombatMenuState::CombatMenuState(const StateConfig& config, Player& player_)
    : State(config), menu_items_(static_cast<sf::Vector2f>(window().getSize()), 1, 2),
      player_(player_) {
    window().setKeyRepeatEnabled(false);
    this->initMenu();
}

CombatMenuState::~CombatMenuState() {}

void CombatMenuState::update([[maybe_unused]] sf::Time dTime) {}

void CombatMenuState::render(sf::RenderTarget& target) {
    this->menu_items_.render(target);
}
void CombatMenuState::handleEvent(const sf::Event& event, [[maybe_unused]] sf::Time dTime) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::A) {
            this->menu_items_.moveCursorLeft();
        } else if (event.key.code == sf::Keyboard::D) {
            this->menu_items_.moveCursorRight();
        } else if (event.key.code == sf::Keyboard::Enter) {
            player_.setCombatAction((menu_items_.getCurrentSelectedItem() == 0)
                                        ? Player::CombatAction::Fight
                                        : Player::CombatAction::Run);
            status = StateStatus::Finished;
        }
        if (handleOtherKeys(event.key)) {
            player_.setCombatAction(Player::CombatAction::None);
            status = StateStatus::Finished;
        }
    }
}

void CombatMenuState::pause() {
    status = StateStatus::Paused;
}

void CombatMenuState::resume() {
    status = StateStatus::Running;
}

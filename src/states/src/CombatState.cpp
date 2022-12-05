#include "CombatState.h"
#include "CombatMenuState.h"
#include "DialogState.h"

void CombatState::initBackgroundElements() {
    this->background.setFillColor(sf::Color::Cyan);

    this->enemy.scaleSprite({ -3.f, 3.f });
    this->enemy.setPosition({ this->background.getGlobalBounds().width * 0.85f,
                              this->background.getGlobalBounds().height * 0.1f });

    player_starting_position_ = player.getSprite().getPosition();
    this->player.scaleSprite({ 5.f, 5.f });
    this->player.setPosition({ this->background.getGlobalBounds().width * 0.25f,
                               this->background.getGlobalBounds().height * 0.33f });
}

void CombatState::deinitBackgroundElements() {
    player.scaleSprite({ 1.0f / 5.0f, 1.0f / 5.0f });
    player.setPosition(player_starting_position_.x, player_starting_position_.y);
}

CombatState::CombatState(const StateConfig& config, Player& player, Slime&& enemy)
    : State(config), background(sf::Vector2f{ window().getSize() }), player(player),
      enemy(std::move(enemy)), combat_states{} {
    combat_states.emplace_back(
        std::move(std::make_unique<CombatMenuState>(state_config, player, this->enemy)));
    this->initBackgroundElements();
}

CombatState::~CombatState() {}

void CombatState::update(sf::Time dTime) {
    // Default: update background and element to render (if there are any).
    for (auto& elem : combat_states) {
        elem->update(dTime);
    }

    player.update(dTime);
    enemy.update(dTime);
}

void CombatState::render(sf::RenderTarget& target) {
    renderBackgroundElements(target);

    for (auto& elem : combat_states) {
        elem->render(target);
    }
}
void CombatState::handleEvent(const sf::Event& event, sf::Time dTime) {
    auto& top_state = combat_states.back();
    top_state->handleEvent(event, dTime);

    StateStatus top_state_status = top_state->getStatus();

    if (top_state_status == StateStatus::Finished) {
        combat_states.pop_back();

        if (combat_states.empty()) {
            status = StateStatus::Finished;

            // reset player
            deinitBackgroundElements();
        }

        // Whenever we end up with a single state in the combat_states after a call to
        // pop_back(), it means that either the player's turn or the enemy's one is terminated.
        // TODO: actually when player selects RUN, enemy shouldn't perform its turn (if slower).
        if (combat_states.size() == 1) {
            // Switch turn
            isPlayerTurn_ = !isPlayerTurn_;
            if (!isPlayerTurn_ && enemy.stats_.hp > 0) {
                // TODO verify existence of Combat behavior.
                enemy.behaviors_.at("Combat").update();
                combat_states.push_back(
                    std::make_unique<DialogState>(state_config, "Enemy's turn."));
            };
        }
    } else if (top_state_status == StateStatus::AddState) {
        combat_states.emplace_back(top_state->getNextState());
    }
}

void CombatState::renderBackgroundElements(sf::RenderTarget& target) {
    target.draw(this->background);
    this->enemy.render(target);
    this->player.render(target);
}

void CombatState::pause() {
    status = StateStatus::Paused;
}

void CombatState::resume() {
    status = StateStatus::Running;
}

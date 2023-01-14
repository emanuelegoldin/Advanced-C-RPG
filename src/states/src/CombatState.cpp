#include "CombatState.h"

#include <fmt/core.h>

#include "CombatMenuState.h"
#include "DialogState.h"

#include "CombatResult.h"

void CombatState::initBackgroundElements() {
    background_.setFillColor(sf::Color::Cyan);

    enemy_starting_position_ = enemy_.getPosition();
    enemy_.scaleSprite({ -3.f, 3.f });
    enemy_.setPosition({ this->background_.getGlobalBounds().width * 0.85f,
                         this->background_.getGlobalBounds().height * 0.1f });

    player_starting_position_ = player_.getSprite().getPosition();
    player_.scaleSprite({ 5.f, 5.f });
    player_.setPosition({ this->background_.getGlobalBounds().width * 0.25f,
                          this->background_.getGlobalBounds().height * 0.33f });
}

void CombatState::deinitBackgroundElements() {
    player_.scaleSprite({ 1.0f / 5.0f, 1.0f / 5.0f });
    player_.setPosition(player_starting_position_);

    enemy_.scaleSprite({ 1.0f / -3.f, 1.0f / 3.f });
    enemy_.setPosition(enemy_starting_position_);
}

CombatState::CombatState(const StateConfig& config, Player& player, Enemy& enemy)
    : State(config), background_(sf::Vector2f{ window().getSize() }), player_(player),
      enemy_(enemy), order_{ CombatOrder::CombatStart } {
    initBackgroundElements();
    player_.setIdle();
    enemy_.startCombat();
}

CombatState::~CombatState() {}

void CombatState::update(sf::Time dTime) {
    if (combat_states_.empty()) {
        advanceState();
    }

    player_.update(dTime);
    enemy_.update(dTime);
}

void CombatState::render(sf::RenderTarget& target) {
    renderBackgroundElements(target);

    for (auto& elem : combat_states_) {
        elem->render(target);
    }
}
void CombatState::handleEvent(const sf::Event& event, sf::Time dTime) {
    if (combat_states_.empty()) {
        return;
    }

    auto& top_state = combat_states_.back();
    top_state->handleEvent(event, dTime);

    StateStatus top_state_status = top_state->getStatus();

    if (top_state_status == StateStatus::Finished) {
        combat_states_.pop_back();
    }
}

void CombatState::advanceState() {
    switch (order_) {
        case CombatOrder::CombatStart:
            combat_states_.emplace_back(std::make_unique<DialogState>(
                state_config, fmt::format("You encounter {}.", enemy_.getName())));
            order_ = CombatOrder::PlayerChooseAction;
            break;
        case CombatOrder::PlayerChooseAction:
            combat_states_.emplace_back(std::make_unique<CombatMenuState>(state_config, player_));
            order_ = CombatOrder::ShowBattleOrder;
            break;
        case CombatOrder::ShowBattleOrder:
            enemy_.chooseCombatAction(player_);
            evaluateBattleOrder();
            order_ = CombatOrder::PerformAction1;
            break;
        case CombatOrder::PerformAction1: {
            order_ = performTurn(0);
            break;
        }
        case CombatOrder::PerformAction2: {
            order_ = performTurn(1);
            break;
        }
        case CombatOrder::EvaluateCombatState:
            showBattleState();
            order_ = (enemy_.isAlive() && player_.isAlive()) ? CombatOrder::PlayerChooseAction
                                                             : CombatOrder::CombatEnd;
            break;
        case CombatOrder::CombatEnd:
            status = StateStatus::Finished;
            // reset player
            deinitBackgroundElements();
            enemy_.finishCombat();
            break;
    }
}

CombatState::CombatOrder CombatState::performTurn(uint32_t turn) {
    if (!player_.isAlive() || !enemy_.isAlive()) {
        return CombatOrder::EvaluateCombatState;
    }

    CombatOrder next = (turn == 0) ? CombatOrder::PerformAction2 : CombatOrder::EvaluateCombatState;
    bool player_turn = (turn == 0 && player_starts_) || (turn == 1 && !player_starts_);

    std::string msg = (player_turn) ? performPlayerTurn() : performEnemyTurn();
    combat_states_.emplace_back(std::make_unique<DialogState>(state_config, msg));

    if (player_turn) {
        auto [initiative, action] = player_.getCombatAction();
        if (action == Player::CombatAction::Run) {
            next = CombatOrder::CombatEnd;
        }
    }

    return next;
}

void CombatState::showBattleState() {
    std::string msg;

    if (enemy_.isAlive() && player_.isAlive()) {
        msg = fmt::format("The fight continues.\nYou have {} hp left.\nYour enemy the mighty "
                          "{} has {} hp left.",
                          player_.getHp(), enemy_.getName(), enemy_.getHp());
    } else if (enemy_.isAlive()) {
        msg = fmt::format("Game over, you were no match for the wrath\n of the mighty {}.",
                          enemy_.getName());
    } else {
        msg = fmt::format("Victory, you prevail against the {} and continue\n your quest.",
                          enemy_.getName());
    }

    combat_states_.emplace_back(std::make_unique<DialogState>(state_config, msg));
}

void CombatState::evaluateBattleOrder() {
    const std::string& enemy_action_name = enemy_.getCombatActionName();
    uint32_t enemy_initiative = enemy_.getInitiative();

    uint32_t player_initiative = player_.getCombatAction().first;
    player_starts_ = (enemy_initiative >= player_initiative);

    std::string msg = fmt::format(
        "Plyer initiative {}\nEnemy performs {} with initiative {}\n{} starts", player_initiative,
        enemy_action_name, enemy_initiative, ((player_starts_) ? "Player" : enemy_.getName()));
    combat_states_.emplace_back(std::make_unique<DialogState>(state_config, msg));
}

std::string CombatState::performPlayerTurn() {
    CombatResult result = player_.performCombatAction(enemy_);
    return fmt::format("You use {}.\n{}", result.action_name, result.action_result);
}

std::string CombatState::performEnemyTurn() {
    CombatResult result = enemy_.performCombatAction(player_);
    return fmt::format("The {} uses {}.\n{}", enemy_.getName(), result.action_name,
                       result.action_result);
}

void CombatState::renderBackgroundElements(sf::RenderTarget& target) {
    target.draw(this->background_);
    enemy_.render(target);
    player_.render(target);
}

void CombatState::pause() {
    status = StateStatus::Paused;
}

void CombatState::resume() {
    status = StateStatus::Running;
}

#include "CombatState.h"

#include <fmt/core.h>

#include "CombatResult.h"
#include "GameOverState.h"

void CombatState::initCombatMenu() {
    auto combat_config = resources.config.guiConfig(menu_config_file);

    const sf::Font& font = resources.loader.getFont(combat_config, { "configuration", "font" });

    auto items = combat_config.arrayOfTables({ "entries" });
    for (auto& item : items) {
        auto name = item.value<std::string>({ "name" });
        combat_menu_.addItem({ name, font });
    }

    combat_actions_[0] = Player::CombatAction::Fight;
    combat_actions_[1] = Player::CombatAction::Run;

    combat_menu_.setTexture(resources.loader.getTexture(
        combat_config.value<std::string>({ "configuration", "texture" })));
};

void CombatState::initFeedbackDialog() {
    feedback_dialog_.setTexture(resources.loader.getTexture(
        guiConfig(dialog_config_file).value<std::string>({ "configuration", "texture" })));
}

void CombatState::initBackgroundElements() {

    background_texture_ =
        player_.isInZone1() ? resources.loader.getTexture(
                                  stateConfig(state_config_file)
                                      .value<std::string>({ "forest_background", "texture" }),
                                  stateConfig(state_config_file)
                                      .value<sf::IntRect>({ "forest_background", "texture_area" }))
                            : resources.loader.getTexture(
                                  stateConfig(state_config_file)
                                      .value<std::string>({ "castle_background", "texture" }),
                                  stateConfig(state_config_file)
                                      .value<sf::IntRect>({ "castle_background", "texture_area" }));

    background_.setTexture(background_texture_);

    enemy_starting_position_ = enemy_.getPosition();
    enemy_.scaleSprite({ -3.f, 3.f });
    enemy_.setPosition(
        { resources.window.getSize().x * 0.85f, resources.window.getSize().y * 0.55f });

    player_starting_position_ = player_.getPosition();
    player_.scaleSprite({ 3.5f, 3.5f });
    player_.setPosition(
        { resources.window.getSize().x * 0.1f, resources.window.getSize().y * 0.55f });
    player_.faceRight();
}

void CombatState::deinitBackgroundElements() {
    player_.scaleSprite({ 1.f / 3.5f, 1.f / 3.5f });
    player_.setPosition(player_starting_position_);

    enemy_.scaleSprite({ 1.0f / -3.f, 1.0f / 3.f });
    enemy_.setPosition(enemy_starting_position_);
}

CombatState::CombatState(const StateResources& resources, Player& player, Enemy& enemy,
                         MenuResult& result)
    : State(resources), background_(), background_texture_(), player_(player),
      enemy_(enemy), order_{ CombatOrder::CombatStart }, result_(result),
      feedback_dialog_(
          static_cast<sf::Vector2f>(window().getSize()),
          resources.loader.getFont(guiConfig(dialog_config_file), { "configuration", "font" }),
          guiConfig(dialog_config_file)),
      interaction_dialog_(
          static_cast<sf::Vector2f>(window().getSize()),
          guiConfig(interact_dialog_config_file),
          loader()),
      combat_menu_(static_cast<sf::Vector2f>(window().getSize()), guiConfig(menu_config_file)),
      background_animation_(background_, stateConfig(state_config_file).table({ "animation" })) {
    initBackgroundElements();
    initFeedbackDialog();
    initCombatMenu();
    player_.setIdle();
    enemy_.startCombat();

    updateAudio();
    renderTexture.create(window().getSize().x, window().getSize().y);

    // By default, when we exit the battle we want to continue when we go back to
    // GameState (GameState does not consume/clean previous pause_result_).
    // Otherwise (e.g. GameOver) --> change action.
    result_.action = MenuAction::Continue;
    interaction_dialog_.setDescription(
            guiConfig(interact_dialog_config_file).value<std::string>({ "descriptions", "select" })
            );
}

CombatState::~CombatState() {}

void CombatState::update(sf::Time dTime) {
    if (status != StateStatus::Finished &&
        !(feedback_dialog_.isActive() || combat_menu_.isActive())) {
        advanceState();
    }

    player_.update(dTime);
    enemy_.update(dTime);
    // Only castle background has an animation.
    if (player_.isInZone1())
        background_animation_.update(dTime);
}

void CombatState::render(sf::RenderTarget& target) {
    renderBackgroundElements(target);

    if (combat_menu_.isActive()) {
        combat_menu_.render(target);
    } else if (feedback_dialog_.isActive())
        feedback_dialog_.render(target);
    interaction_dialog_.render(target);
}
void CombatState::handleEvent(const sf::Event& event, [[maybe_unused]] sf::Time dTime) {
    if (combat_menu_.isActive()) {
        combat_menu_.handleEvent(event);
        if (combat_menu_.execute_secret_combo_)
            player_.setCombatAction(Player::CombatAction::None);
        player_.setCombatAction(combat_actions_[combat_menu_.getCurrentSelectedItem()]);
    } else if (feedback_dialog_.isActive())
        feedback_dialog_.handleEvent(event);
}

void CombatState::advanceState() {
    switch (order_) {
        case CombatOrder::CombatStart:
            showFeedbackDialog(fmt::format("You encounter {}.", enemy_.getName()));
            order_ = CombatOrder::PlayerChooseAction;
            break;
        case CombatOrder::PlayerChooseAction:
            showCombatMenu();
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
            if (!player_.isAlive()) {
                status = StateStatus::AddState;
                nextState = std::make_unique<GameOverState>(
                    resources, std::move(player_.getSprite()), renderTexture.getTexture(), result_);
            }

            if (enemy_.isDefeated())
                player_.gainExpPoints(enemy_.getExperience());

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
    showFeedbackDialog(msg);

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

    showFeedbackDialog(msg);
}

void CombatState::evaluateBattleOrder() {
    const std::string& enemy_action_name = enemy_.getCombatActionName();
    uint32_t enemy_initiative = enemy_.getInitiative();

    uint32_t player_initiative = player_.getCombatAction().first;
    player_starts_ = (enemy_initiative >= player_initiative);

    std::string msg = fmt::format(
        "Plyer initiative {}\nEnemy performs {} with initiative {}\n{} starts", player_initiative,
        enemy_action_name, enemy_initiative, ((player_starts_) ? "Player" : enemy_.getName()));
    showFeedbackDialog(msg);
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

void CombatState::showFeedbackDialog(const std::string& message) {
    feedback_dialog_.setMessage(message);
    feedback_dialog_.setShow();
}

void CombatState::renderBackgroundElements(sf::RenderTarget& target) {
    target.draw(background_);
    enemy_.render(target);
    player_.render(target);
}

void CombatState::showCombatMenu() {
    combat_menu_.setShow();
}

void CombatState::pause() {
    status = StateStatus::Paused;
}

void CombatState::resume() {
    updateAudio();
    switch (result_.action) {
        using enum MenuAction;
        case Load:
        case Quit: status = StateStatus::Finished; break;
        default: status = StateStatus::Running; break;
    }
}

void CombatState::updateAudio() {
    if (enemy_.getName() == "Big ol slime" || enemy_.getName() == "Trevor") {
        resources.musicService.playMusic(MusicType::Combat2);
    } else {
        resources.musicService.playMusic(MusicType::Combat1);
    }
    resources.sfxService.stopBackgroundSfx();
}
#pragma once

#include "DialogBox.h"
#include "Player.h"
#include "Selection.h"
#include "State.h"
#include "enemies/Enemy.h"
struct EquipmentModifier {
    uint32_t damage_ = 0;
    uint32_t armor_ = 0;
};

class CombatState : public State {
  private:
    enum class CombatOrder {
        CombatStart,
        PlayerChooseAction,
        ShowBattleOrder,
        PerformAction1,
        PerformAction2,
        EvaluateCombatState,
        CombatEnd
    };

    EquipmentModifier equipment_modifier;

  private:
    sf::Sprite background_;
    sf::Texture background_texture_;
    Player& player_;
    Enemy& enemy_;
    CombatOrder order_;
    bool player_starts_;

    DialogBox feedback_dialog_;
    Selection<sf::Text> combat_menu_;
    std::unordered_map<int, Player::CombatAction> combat_actions_;

    sf::Vector2f player_starting_position_;

    void initCombatMenu();
    void initFeedbackDialog();
    void initBackgroundElements();
    void deinitBackgroundElements();
    void renderBackgroundElements(sf::RenderTarget& target);
    void advanceState();
    CombatOrder performTurn(uint32_t turn);
    void showBattleState();
    void evaluateBattleOrder();
    std::string performPlayerTurn();
    std::string performEnemyTurn();
    void showFeedbackDialog(const std::string& message);
    void showCombatMenu();
    void loadEquippedWeapon();

  public:
    CombatState(const StateConfig& config, Player& player, Enemy& enemy);
    virtual ~CombatState();

    void pause() override;
    void resume() override;
    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, sf::Time dTime);
    void updateMousePositions(){};
};

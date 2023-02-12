#pragma once

#include "Animation.h"
#include "CombatMenu.h"
#include "DialogBox.h"
#include "MenuResult.h"
#include "Player.h"
#include "State.h"
#include "enemies/Enemy.h"
#include "InteractDialog.h"

class CombatState : public State {
  private:
    inline static const std::string state_config_file = "combat";
    inline static const std::string menu_config_file = "combat_menu";
    inline static const std::string dialog_config_file = "combat_dialog";
    inline static const std::string interact_dialog_config_file = "interact_dialog";

    enum class CombatOrder {
        CombatStart,
        PlayerChooseAction,
        ShowBattleOrder,
        PerformAction1,
        PerformAction2,
        EvaluateCombatState,
        CombatEnd
    };

  private:
    sf::Sprite background_;
    sf::Texture background_texture_;
    Player& player_;
    Enemy& enemy_;
    CombatOrder order_;
    bool player_starts_;

    MenuResult& result_;
    sf::RenderTexture renderTexture;

    DialogBox feedback_dialog_;
    InteractDialog interaction_dialog_;
    CombatMenu<sf::Text> combat_menu_;
    std::unordered_map<int, Player::CombatAction> combat_actions_;

    Animation background_animation_;

    sf::Vector2f player_starting_position_;
    sf::Vector2f enemy_starting_position_;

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
    void initBackgroundAnimation(const config::ConfigTable& table);
    void updateAudio();

  public:
    CombatState(const StateResources& resources, Player& player, Enemy& enemy, MenuResult& result);
    virtual ~CombatState();

    void pause() override;
    void resume() override;
    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, sf::Time dTime);
    void updateMousePositions(){};
};

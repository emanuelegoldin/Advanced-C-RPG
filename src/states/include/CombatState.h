#ifndef COMBATSTATE_H
#define COMBATSTATE_H

#include "Player.h"
#include "State.h"
#include "enemies/Enemy.h"

#include "CombatMenuState.h"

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

  private:
    sf::RectangleShape background_;
    Player& player_;
    Enemy& enemy_;
    CombatOrder order_;
    bool player_starts_;

    std::vector<std::unique_ptr<State>> combat_states_;

    sf::Vector2f player_starting_position_;
    sf::Vector2f enemy_starting_position_;

    void initBackgroundElements();
    void deinitBackgroundElements();
    void renderBackgroundElements(sf::RenderTarget& target);
    void advanceState();
    CombatOrder performTurn(uint32_t turn);
    void showBattleState();
    void evaluateBattleOrder();
    std::string performPlayerTurn();
    std::string performEnemyTurn();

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

#endif

#ifndef COMBATSTATE_H
#define COMBATSTATE_H

#include "Player.h"
#include "Slime.h"
#include "State.h"
class CombatState : public State {
  public:
    enum class Action : int { NONE, FIGHT, RUN };

  private:
    sf::RectangleShape background;
    Player& player;
    Slime enemy;
    std::vector<std::unique_ptr<State>> renderingVector = {};
    int enemyHp = 3;

    bool initial_loop_ = true;
    bool combat_finished_ = false;

    void initBackgroundElements();
    void renderBackgroundElements(sf::RenderTarget& target);
    void updateRenderingVector();
    void performAction(Action action);

  public:
    CombatState(sf::RenderWindow& window, const config::GameConfig& config, Player& player,
                Slime&& enemy);
    virtual ~CombatState();

    void pause() override{};
    void resume() override{};
    void update(const float& dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, const float& dTime);
    void updateMousePositions(){};

    StateStatus status() const override;
    std::unique_ptr<State> nextState() const override;
};

#endif
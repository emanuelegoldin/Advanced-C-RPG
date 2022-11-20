#ifndef COMBATSTATE_H
#define COMBATSTATE_H

#include "Player.h"
#include "Slime.h"
#include "State.h"

class CombatState : public State {
  private:
    sf::RectangleShape background;
    Player& player;
    Slime enemy;
    std::vector<std::unique_ptr<State>> renderingVector;

    sf::Vector2f player_starting_position_;

    void initBackgroundElements();
    void deinitBackgroundElements();
    void renderBackgroundElements(sf::RenderTarget& target);

  public:
    CombatState(const StateConfig& config, Player& player, Slime&& enemy);
    virtual ~CombatState();

    void pause() override;
    void resume() override;
    void update(const float& dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, const float& dTime);
    void updateMousePositions(){};
};

#endif
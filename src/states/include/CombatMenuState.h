#ifndef COMBATMENUSTATE_H
#define COMBATMENUSTATE_H

#include <memory>

#include "Player.h"
#include "Selection.h"
#include "State.h"

class CombatMenuState : public State {
  private:
    Selection<sf::Text> menu_items_;
    Player& player_;

    void initMenu();

  public:
    explicit CombatMenuState(const StateConfig& config, Player& player_);
    virtual ~CombatMenuState();

    void pause() override;
    void resume() override;
    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, sf::Time dTime) override;
};

#endif
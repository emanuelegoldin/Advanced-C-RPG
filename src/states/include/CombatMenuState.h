#ifndef COMBATMENUSTATE_H
#define COMBATMENUSTATE_H

#include <memory>

#include "Player.h"
#include "Selection.h"
#include "Slime.h"
#include "State.h"

class CombatMenuState : public State {
  private:
    enum class Action : int { NONE, FIGHT, RUN };

    Selection<sf::Text> menuItems;

    Player& player_;
    Slime& slime_;

    bool close_menu_;

    void initMenu();
    void performAction(Action action);

  public:
    explicit CombatMenuState(const StateConfig& config, Player& player, Slime& slime);
    virtual ~CombatMenuState();

    void pause() override;
    void resume() override;
    void update(const float& dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, const float& dTime) override;
    void updateMousePositions();

    StateStatus getStatus() override;
};

#endif
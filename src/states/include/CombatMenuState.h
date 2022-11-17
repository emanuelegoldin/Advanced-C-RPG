#ifndef COMBATMENUSTATE_H
#define COMBATMENUSTATE_H

#include "CombatState.h"
#include "Font.h"
#include "Selection.h"
#include "State.h"
#include <iostream>
#include <memory>

class CombatMenuState : public State {
  private:
    Font font;
    Selection<sf::Text> menuItems;
    CombatState::Action action_;

    void initMenu();

  public:
    CombatMenuState(sf::RenderWindow& window, const config::GameConfig& config);
    virtual ~CombatMenuState();

    void pause() override{};
    void resume() override{};
    void update(const float& dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, const float& dTime) override;
    void updateMousePositions();

    CombatState::Action getAction() const;

    StateStatus status() const override;
    std::unique_ptr<State> nextState() const override;
};

#endif
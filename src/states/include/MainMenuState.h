#ifndef MAINMENUSTATE_H
#define MAINMENUSTATE_H

#include <optional>

#include "Button.h"
#include "GameState.h"
#include "State.h"

class MainMenuState : public State {
  private:
    sf::RectangleShape background;
    Button startButton;

    bool start_game_;

  public:
    explicit MainMenuState(const StateConfig& config);
    ~MainMenuState();

    void pause() override;
    void resume() override;
    void update(const float& dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, const float& dTime) override;
};

#endif

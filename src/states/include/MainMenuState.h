#ifndef MAINMENUSTATE_H
#define MAINMENUSTATE_H

#include <optional>

#include "Button.h"
#include "Font.h"
#include "GameState.h"
#include "State.h"

class MainMenuState : public State {
  private:
    sf::RectangleShape background;
    Font font;
    Button startButton;

    bool start_game_;

  public:
    MainMenuState(sf::RenderWindow& window, const config::GameConfig& config);
    ~MainMenuState();

    void pause() override;
    void resume() override;
    void update(const float& dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, const float& dTime) override;

    StateStatus status() const override;
    std::unique_ptr<State> nextState() const override;
};

#endif

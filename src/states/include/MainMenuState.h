#ifndef MAINMENUSTATE_H
#define MAINMENUSTATE_H

#include <optional>

#include "Button.h"
#include "GameState.h"
#include "State.h"

class MainMenuState : public State {
  private:
    sf::RectangleShape background;
    std::map<std::string, std::unique_ptr<UiComponent>> ui_components;
    inline static const std::string quit_button_id = "QUIT_BUTTON";
    inline static const std::string start_button_id = "START_BUTTON";

  public:
    explicit MainMenuState(const StateConfig& config);
    ~MainMenuState();

    void pause();
    void resume();
    void update(sf::Time dTime);
    void render(sf::RenderTarget& target);
    void handleEvent(const sf::Event& event, sf::Time dTime);

    void initButtons();
    void updateButtonStates();
    void handleButtonPress();
};

#endif

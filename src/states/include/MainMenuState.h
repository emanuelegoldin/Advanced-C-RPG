#ifndef MAINMENUSTATE_H
#define MAINMENUSTATE_H

#include <optional>

#include "State.h"
#include "UiComponent.h"

class MainMenuState : public State {
  private:
    sf::RectangleShape background;
    std::map<std::string, std::unique_ptr<UiComponent>> ui_components;
    inline static const std::string quit_button_id = "QUIT_BUTTON";
    inline static const std::string continue_buttion_id = "CONTINUE_BUTTON";
    inline static const std::string start_button_id = "START_BUTTON";

  public:
    explicit MainMenuState(const StateConfig& config);
    ~MainMenuState() override;

    void pause() override;
    void resume() override;
    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, sf::Time dTime) override;

    void initButtons();
    void updateButtonStates();
    void handleButtonPress();
};

#endif

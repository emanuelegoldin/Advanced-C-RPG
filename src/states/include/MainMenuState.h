#pragma once

#include <optional>

#include "State.h"
#include "UiComponent.h"

#include "Save.h"

class MainMenuState : public State {
  private:
    sf::RectangleShape backgroundImage;
    sf::RectangleShape backgroundColor;
    sf::RectangleShape title;
    std::map<std::string, std::unique_ptr<UiComponent>> ui_components;
    inline static const std::string quit_button_id = "QUIT_BUTTON";
    inline static const std::string continue_buttion_id = "CONTINUE_BUTTON";
    inline static const std::string start_button_id = "START_BUTTON";
    inline static const sf::Color background_color = sf::Color(211, 240, 217);

    std::optional<Save> continue_save_;

  public:
    explicit MainMenuState(const StateResources& resources);
    ~MainMenuState() override;

    void pause() override;
    void resume() override;
    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, sf::Time dTime) override;

    void initButtons();
    void updateButtonStates();
    void handleButtonPress();

  private:
    bool isSaveSelected() const;
    void showSaveSelection();
    void startGameWithSave();
};

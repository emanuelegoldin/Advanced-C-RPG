#pragma once

#include "MenuState.h"
#include "PauseMenuResult.h"
#include "Save.h"
#include "UiComponent.h"


class GameOverState : public MenuState {
  private:
    inline static const std::string quit_button_id = "QUIT_BUTTON";
    inline static const std::string load_button_id = "LOAD_BUTTON";
    inline static const std::string game_over_text_id = "GAME_OVER_TEXT";
    inline static const std::string game_over_config_file = "game_over";
    inline static const std::string dialog_config_file = "game_over_dialog";

    inline static const sf::Color background_color{ 255, 255, 255, 125 };
    inline static const sf::Color activeBtnColor = sf::Color::White;
    inline static const sf::Color baseBtnColor = sf::Color::White;
    inline static const sf::Color hoverBtnColor = sf::Color::White;

    sf::Sprite player_sprite_;
    PauseMenuResult& result_;
    sf::RectangleShape background_;
    sf::Text game_over_text_;

    void initUiComponent();
    void initGameOverLabel();
    void initButtons(const sf::Font& font);

    void handleButtonPress();
    void selectSave();
    void quitGame();

  public:
    explicit GameOverState(const StateResources& resources, sf::Sprite playerSprite,
                           const sf::Texture& background, PauseMenuResult& result);

    virtual void resume() override;
    virtual void render(sf::RenderTarget& target) override;
    virtual void handleEvent(const sf::Event& event, sf::Time dTime) override;
};
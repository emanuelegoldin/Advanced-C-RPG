#pragma once

#include "PauseMenuResult.h"
#include "Save.h"
#include "State.h"
#include "UiComponent.h"

class GameOverState : public State {
  private:
    inline static const std::string quit_button_id = "QUIT_BUTTON";
    inline static const std::string load_button_id = "LOAD_BUTTON";
    inline static const std::string game_over_dialog = "GAME_OVER_DIALOG";
    inline static const std::string game_over_config_file = "game_over";
    inline static const std::string dialog_config_file = "game_over_dialog";
    inline static const sf::Color background_color{ 255, 255, 255, 125 };

    std::unordered_map<std::string, std::unique_ptr<UiComponent>> ui_components_;

    // Show dead animation (const is ok if we call updateAnimation? --> it modifies the object)
    const Player& player_;
    PauseMenuResult& result_;
    sf::RectangleShape background_;

    void initUiComponent();
    void initDialog(const sf::Font& font);
    void initButtons(const sf::Font& font);

    void handleButtonPress();
    void selectSave();
    void quitGame();

  public:
    explicit GameOverState(const StateResources& resources, const Player& player,
                           const sf::Texture& background, PauseMenuResult& result);

    // We may want to make pause and resume virtual but not enforce implementation (!= =0)
    virtual void pause() override;
    virtual void resume() override;
    virtual void update(sf::Time dTime) override;
    virtual void render(sf::RenderTarget& target) override;
    virtual void handleEvent(const sf::Event& event, sf::Time dTime) override;
};
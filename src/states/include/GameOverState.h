#pragma once

#include "Save.h"
#include "State.h"
#include "UiComponent.h"

enum class GameOverAction { Quit, Load };

struct GameOverResult {
    GameOverAction action;
    std::optional<Save> target_save;
};

class GameOverState : public State {
  private:
    inline static const std::string quit_button = "QUIT_BUTTON";
    inline static const std::string load_button = "LOAD_BUTTON";
    inline static const std::string game_over_dialog = "GAME_OVER_DIALOG";
    inline static const std::string game_over_config_file = "game_over";
    inline static const std::string dialog_config_file = "game_over_dialog";

    std::unordered_map<std::string, std::unique_ptr<UiComponent>> ui_components_;

    // Show dead animation (const is ok if we call updateAnimation? --> it modifies the object)
    const Player& player_;
    GameOverResult result_;

    void initUiComponent();
    void initDialog(const sf::Font& font);
    void initButtons(const sf::Font& font);

  public:
    explicit GameOverState(const StateResources& resources, const Player& player,
                           GameOverResult& result);

    // We may want to make pause and resume virtual but not enforce implementation (!= =0)
    virtual void pause() override;
    virtual void resume() override;
    virtual void update(sf::Time dTime) override;
    virtual void render(sf::RenderTarget& target) override;
    virtual void handleEvent(const sf::Event& event, sf::Time dTime) override;
};
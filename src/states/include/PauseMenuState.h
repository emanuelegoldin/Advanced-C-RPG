#pragma once

#include "UiComponent.h"

#include "Save.h"

#include "State.h"

enum class PauseMenuAction : uint32_t { Continue, Save, Load, Quit };

struct PauseMenuResult {
    PauseMenuAction action;
    std::optional<Save> target_save;
};

class PauseMenuState : public State {
  public:
    explicit PauseMenuState(const StateResources& resources, const sf::Texture& background,
                            PauseMenuResult& output);

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, sf::Time dTime) override;

    void pause() override;
    void resume() override;

  private:
    void handleButtonPress();
    void continueGame();
    void selectSave(PauseMenuAction action);
    void quitGame();

    bool shouldClose() const;
    void closeMenu();

    void resetResult();
    void initButtons();

  private:
    inline static const std::string quit_button_id = "QUIT_BUTTON";
    inline static const std::string continue_button_id = "CONTINUE_BUTTON";
    inline static const std::string load_button_id = "LOAD_BUTTON";
    inline static const std::string save_button_id = "SAVE_BUTTON";

    inline static const sf::Color background_color{ 255, 255, 255, 125 };

  private:
    sf::RectangleShape background_;
    std::map<std::string, std::unique_ptr<UiComponent>> ui_components_;

    PauseMenuResult& result_;
};

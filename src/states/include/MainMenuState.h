#ifndef MAINMENUSTATE_H
#define MAINMENUSTATE_H

#include <optional>

#include "GameState.h"
#include "Button.h"
#include "Font.h"

class MainMenuState :
    public State
{
private:
    sf::RectangleShape background;
    Font font;
    std::map<std::string, std::unique_ptr<UiComponent>> ui_components;
    inline static const std::string quit_button_id = "QUIT_BUTTON";
    inline static const std::string start_button_id = "START_BUTTON";

public:
    MainMenuState(sf::RenderWindow& window);
    ~MainMenuState();

    void pause();
    void resume();
    void update(const sf::Time& dTime);
    void render(sf::RenderTarget& target);
    void handleEvent(const sf::Event& event, const sf::Time& dTime);

    static inline constexpr const char* MAIN_MENU_STATE_FONT = "fonts/alagard.ttf";

    void initButtons();
    void updateButtonStates();
    void handleButtonPress();
};

#endif

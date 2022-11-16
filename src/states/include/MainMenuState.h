#ifndef MAINMENUSTATE_H
#define MAINMENUSTATE_H

#include <optional>

#include "Button.h"
#include "Font.h"
#include "GameState.h"


class MainMenuState : public State {
  private:
    sf::RectangleShape background;
    Font font;
    Button startButton;

  public:
    MainMenuState(sf::RenderWindow& window, statesStackRef statesStack);
    ~MainMenuState();

    void pause();
    void resume();
    void update(const float& dTime);
    void render(sf::RenderTarget& target);
    void handleEvent(const sf::Event& event, const float& dTime);

  public:
    static inline constexpr const char* MAIN_MENU_STATE_FONT = "fonts/alagard.ttf";
};

#endif

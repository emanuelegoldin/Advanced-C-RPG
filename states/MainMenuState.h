#ifndef MAINMENUSTATE_H
#define MAINMENUSTATE_H

#include "GameState.h"
#include "Button.h"

class MainMenuState :
    public State
{
private:
    bool isPaused = false;
    sf::RectangleShape background;
    sf::Font font;
    Button* startButton;

    void initFonts();

public:
    MainMenuState(sf::RenderWindow* window);
    ~MainMenuState();

    void pause();
    void resume();
    void update(const float& dTime);
    void render(sf::RenderTarget* target = nullptr);
    void handleEvent(const sf::Event& event, const float& dTime);

};

#endif

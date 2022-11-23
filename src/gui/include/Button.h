#ifndef BUTTON_H
#define BUTTON_H

#include <cstdlib>
#include <iostream>


// SFML includes
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>


#include "Font.h"
#include "UiComponent.h"

class Button : public UiComponent {
  private:
    enum class ButtonState { Default, Hover, Active };
    ButtonState state = ButtonState::Default;
    sf::RectangleShape shape;
    sf::Text text;
    sf::Color baseColor;
    sf::Color hoverColor;
    sf::Color activeColor;

  public:
    Button(sf::Vector2f position, sf::Vector2f dimensions, const std::string& text,
           const Font& font, sf::Color baseColor, sf::Color hoverColor, sf::Color activeColor);
    virtual ~Button();

    void update(sf::Vector2f mousePosView) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() override;
};

#endif

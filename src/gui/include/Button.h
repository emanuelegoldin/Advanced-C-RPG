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

class Button {
  private:
    sf::RectangleShape shape;
    sf::Text text;
    sf::Color baseColor;
    sf::Color hoverColor;
    sf::Color activeColor;

  public:
    Button(sf::Vector2f position, sf::Vector2f dimensions, std::string text, const Font& font,
           sf::Color baseColor, sf::Color hoverColor, sf::Color activeColor);
    ~Button();

    void update(const sf::Vector2f mousePosView);
    void render(sf::RenderTarget& target);
    virtual void pressed();
};

#endif

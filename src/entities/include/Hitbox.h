#ifndef HITBOX_H
#define HITBOX_H

#include <cstdlib>
#include <iostream>

// SFML includes
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

class Hitbox {
  private:
    sf::Sprite& sprite;
    sf::RectangleShape hitbox;
    float offsetX;
    float offsetY;

  public:
    Hitbox(sf::Sprite& sprite, float offsetX, float offsetY, float width, float height);

    // Functions
    bool checkIntersect(const sf::FloatRect& rectF);

    void update();
    void render(sf::RenderTarget& target);
};

#endif

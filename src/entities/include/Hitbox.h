#ifndef HITBOX_H
#define HITBOX_H

#include <iostream>
#include <cstdlib>

// SFML includes
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

class Hitbox {
private:
    sf::Sprite& sprite;
    sf::RectangleShape hitbox;
    float offsetX;
    float offsetY;

public:
    Hitbox(sf::Sprite& sprite, float offsetX, float offsetY, float width, float height);
    virtual ~Hitbox();

    // Functions
    bool checkIntersect(const sf::FloatRect& rectF);

    void update();
    void render(sf::RenderTarget& target);
};

#endif

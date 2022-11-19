#ifndef HITBOX_H
#define HITBOX_H

#include <iostream>
#include <cstdlib>
#include <memory>

// SFML includes
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

class Hitbox {
private:
    sf::RectangleShape hitbox;
    float offsetX;
    float offsetY;

public:
    Hitbox() = default;
    Hitbox(const float &x, const float &y, float offsetX, float offsetY, float width, float height);
    virtual ~Hitbox() = default;

    // Functions
    bool intersects(const sf::FloatRect &rectF);

    virtual const sf::Vector2f &getPosition() const;
    sf::FloatRect getGlobalBounds() const;
    void setPosition(const float &x, const float &y);
    void render(sf::RenderTarget &target);
};

#endif

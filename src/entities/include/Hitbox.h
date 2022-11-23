#ifndef HITBOX_H
#define HITBOX_H

#include <cstdlib>
#include <iostream>
#include <memory>

// SFML includes
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

class Hitbox {
  private:
    sf::RectangleShape hitbox;
    sf::Vector2f offset;

  public:
    Hitbox() = default;
    Hitbox(const sf::Vector2f& position, const sf::Vector2f& offset, const sf::Vector2f& size);

    // Functions
    bool intersects(const sf::FloatRect& rectF);

    const sf::Vector2f& getPosition() const;
    sf::FloatRect getGlobalBounds() const;
    void setPosition(const float& x, const float& y);
    void setPosition(const sf::Vector2f& position);
    void render(sf::RenderTarget& target);
};

#endif

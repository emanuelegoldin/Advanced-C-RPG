#ifndef ENTITY_H
#define ENTITY_H

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <stack>


#include "Animation.h"
#include "Hitbox.h"


// SFML includes
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>


class Entity {
  protected:
    float movementSpeed;
    sf::FloatRect lastPosition;
    sf::Sprite sprite;
    sf::Texture texture;
    std::unordered_map<std::string, Animation> animations;

  public:
    Entity();

    virtual sf::Vector2f getPosition() const;
    virtual void setPosition(float x, float y);
    virtual void setPosition(sf::Vector2f position);
    virtual sf::FloatRect getGlobalBounds() const;
    sf::Vector2i getGridPosition(int gridSize) const;
    const sf::FloatRect& getLastPosition() const;
    float getMovementSpeed() const;
    void setMovementSpeed(float speed);
    const sf::Sprite& getSprite() const;
    float rotation() const;
    void scaleSprite(sf::Vector2f scale);

    virtual void update(sf::Time dTime) = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual void move(sf::Time dTime) = 0;
};

#endif
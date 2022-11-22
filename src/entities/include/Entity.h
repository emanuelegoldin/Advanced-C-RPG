#ifndef ENTITY_H
#define ENTITY_H

#include <iostream>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stack>
#include <optional>

#include "Hitbox.h"
#include "Animation.h"

// SFML includes
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

class Entity
{
protected:
    float movementSpeed;
    sf::FloatRect lastPosition;
    sf::Sprite sprite;
    sf::Texture texture;
    std::unordered_map<std::string, Animation> animations;

public:
	Entity();

    virtual const sf::Vector2f &getPosition() const;
    virtual void setPosition(const float &x, const float &y);
    virtual void setPosition(const sf::Vector2f &position);
    virtual sf::FloatRect getGlobalBounds() const;
    sf::Vector2i getGridPosition(const int &gridSize) const;
    const sf::FloatRect &getLastPosition() const;
    const float &getMovementSpeed() const;
    float &getMovementSpeed();
    const sf::Sprite &getSprite() const;
    float rotation() const;

    virtual void update(sf::Time dTime) = 0;
    virtual void render(sf::RenderTarget &target) = 0;
    virtual void move(sf::Time dTime) = 0;
    virtual void scaleSprite(sf::Vector2f scale);
    virtual void setSpritePosition(sf::Vector2f position);
};

#endif
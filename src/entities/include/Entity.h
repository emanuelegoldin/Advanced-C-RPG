#ifndef ENTITY_H
#define ENTITY_H

#include <iostream>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stack>
#include <optional>

#include "Hitbox.h"

// SFML includes
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

class Entity
{
protected:
    float movementSpeed;
    sf::Vector2f velocity;
    sf::Sprite sprite;
    std::optional<Hitbox> hitbox;
    sf::Texture texture;

public:
	Entity();

    // Component functions
    void createHitbox(const float &x, const float &y, float offsetX, float offsetY, float width, float height);

    // Functions
    virtual const sf::Vector2f &getPosition() const;
    void setPosition(const float &x, const float &y);
    sf::FloatRect getGlobalBounds() const;
    virtual sf::Vector2u getGridPosition(const int &gridSize) const;
    const float &getMovementSpeed() const;
    float &getMovementSpeed();
    const sf::Vector2f &getVelocity() const;
    void stopVelocityX();
    void stopVelocityY();
    const sf::Sprite &getSprite() const;
    float rotation() const;

    virtual void update(const float &dTime) = 0;
    virtual void render(sf::RenderTarget &target) = 0;
    virtual void updateVelocity(const float &dTime) = 0;
    virtual void move(const float &dTime) = 0;
    virtual void scaleSprite(sf::Vector2f scale);
    virtual void setSpritePosition(sf::Vector2f position);
};

#endif
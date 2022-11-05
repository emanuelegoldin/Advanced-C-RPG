#ifndef ENTITY_H
#define ENTITY_H

#include <iostream>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stack>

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
    sf::Sprite sprite;
    Hitbox* hitbox;
    sf::Texture texture;

public:
	Entity();
	virtual ~Entity();

    // Component functions
    void createHitbox(sf::Sprite& spriteRef, float offsetX, float offsetY, float width, float height);

    // Functions
    virtual const sf::Vector2f& getPosition() const;
    const float& getMovementSpeed() const;
    float& getMovementSpeed();
    const sf::Sprite& getSprite() const;
    float rotation() const;
    const sf::Vector2f& position() const;

	virtual void update(const float& dTime) = 0;
	virtual void render(sf::RenderTarget& target) = 0;
	virtual void move(const float x, const float y, const float& dTime) = 0;
};

#endif
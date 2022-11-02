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
private:
    float movementSpeed;

protected:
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

	virtual void update(const float& dTime) = 0;
	virtual void render(sf::RenderTarget& target) = 0;
	virtual void move(const float x, const float y, const float& dTime) = 0;
};

#endif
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
	sf::Sprite sprite;
	float movementSpeed;

    Hitbox* hitbox;

public:
	Entity();
	virtual ~Entity();

    // Getters
    Hitbox *getHitbox() const;

    // Component functions
    void createHitbox(sf::Sprite& sprite, float offsetX, float offsetY, float width, float height);

    // Functions
	virtual void update(const float& dTime) = 0;
	virtual void render(sf::RenderTarget& target) = 0;
	virtual void move(const float x, const float y, const float& dTime) = 0;
};

#endif
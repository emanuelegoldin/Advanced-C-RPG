#ifndef ENTITY_H
#define ENTITY_H

#include <iostream>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stack>

// SFML includes
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

class Entity
{
protected:
	sf::Sprite sprite;
	float movementSpeed;

public:
	Entity();
	virtual ~Entity();

	virtual void update(const float& dTime) = 0;
	virtual void render(sf::RenderTarget& target) = 0;
	virtual void move(const float x, const float y, const float& dTime) = 0;

	const float& getMovementSpeed() const;
	float& getMovementSpeed();

	const sf::Sprite& getSprite() const;
	float rotation() const;
	const sf::Vector2f& position() const;
};

#endif
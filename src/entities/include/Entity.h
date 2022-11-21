#ifndef ENTITY_H
#define ENTITY_H

#include <iostream>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stack>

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
    sf::Sprite sprite;
    std::unique_ptr<Hitbox> hitbox;
    sf::Texture texture;
    std::unordered_map<std::string, Animation> animations;

public:
	Entity();

    // Component functions
    void createHitbox(sf::Sprite &spriteRef, float offsetX, float offsetY, float width, float height);

    // Functions
    virtual const sf::Vector2f &getPosition() const;
    const float &getMovementSpeed() const;
    float &getMovementSpeed();
    const sf::Sprite &getSprite() const;
    float rotation() const;

    virtual void update(const float &dTime) = 0;
    virtual void render(sf::RenderTarget &target) = 0;
    virtual void move(const float &x, const float &y, const float &dTime) = 0;
	virtual void scaleSprite(sf::Vector2f scale);
	virtual void setSpritePosition(sf::Vector2f position);
};

#endif
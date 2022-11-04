#include "Entity.h"

Entity::Entity()
{
}

Entity::~Entity()
{
}

const float& Entity::getMovementSpeed() const {
    return movementSpeed;
}

float& Entity::getMovementSpeed() {
    return movementSpeed;
}

const sf::Sprite& Entity::getSprite() const {
    return sprite;
}

float Entity::rotation() const {
    return sprite.getRotation();
}

const sf::Vector2f& Entity::position() const {
    return sprite.getPosition();
}

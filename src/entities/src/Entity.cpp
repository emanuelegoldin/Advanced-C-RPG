#include "Entity.h"

Entity::Entity()
{
    this->hitbox = nullptr;
}

Entity::~Entity()
{
    delete this->hitbox;
}

void Entity::createHitbox(sf::Sprite& spriteRef, float offsetX, float offsetY, float width, float height) {
    this->hitbox = new Hitbox(spriteRef, offsetX, offsetY, width, height);
}

const sf::Vector2f &Entity::getPosition() const {
    return this->sprite.getPosition();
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

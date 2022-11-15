#include "Entity.h"

#include <memory>

Entity::Entity() {
    hitbox = nullptr;
}

void Entity::createHitbox(const float &x, const float &y, float offsetX, float offsetY, float width, float height) {
    hitbox = std::make_unique<Hitbox>(x, y, offsetX, offsetY, width, height);
}

const sf::Vector2f &Entity::getPosition() const {
    return sprite.getPosition();
}

const float &Entity::getMovementSpeed() const {
    return movementSpeed;
}

float &Entity::getMovementSpeed() {
    return movementSpeed;
}

const sf::Sprite &Entity::getSprite() const {
    return sprite;
}

float Entity::rotation() const {
    return sprite.getRotation();
}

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

sf::Vector2u Entity::getGridPosition(const int &gridSize) const {
    return {static_cast<unsigned>((sprite.getPosition().x + sprite.getLocalBounds().width / 2) / gridSize),
            static_cast<unsigned>((sprite.getPosition().y + sprite.getLocalBounds().height / 2) / gridSize)};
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

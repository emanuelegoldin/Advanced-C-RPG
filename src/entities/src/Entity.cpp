#include "Entity.h"

Entity::Entity() {
    movementSpeed = 0.f;
}

sf::Vector2f Entity::getPosition() const {
    return sprite.getPosition();
}

void Entity::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

void Entity::setPosition(sf::Vector2f position) {
    sprite.setPosition(position);
}

sf::FloatRect Entity::getGlobalBounds() const {
    return sprite.getGlobalBounds();
}

sf::Vector2i Entity::getGridPosition(int gridSize) const {
    return { static_cast<int>((sprite.getPosition().x + sprite.getLocalBounds().width / 2) /
                              static_cast<float>(gridSize)),
             static_cast<int>((sprite.getPosition().y + sprite.getLocalBounds().height / 2) /
                              static_cast<float>(gridSize)) };
}

const sf::FloatRect& Entity::getLastPosition() const {
    return lastPosition;
}

float Entity::getMovementSpeed() const {
    return movementSpeed;
}

void Entity::setMovementSpeed(float speed) {
    movementSpeed = speed;
}

const sf::Sprite& Entity::getSprite() const {
    return sprite;
}

float Entity::rotation() const {
    return sprite.getRotation();
}

void Entity::scaleSprite(sf::Vector2f scale) {
    sprite.scale(scale);
}

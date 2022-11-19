#include "Entity.h"

#include <memory>

Entity::Entity() {
    hitbox = std::nullopt;
    movementSpeed = 0.f;
    velocity = {0, 0};
}

void Entity::createHitbox(const float &x, const float &y, float offsetX, float offsetY, float width, float height) {
    hitbox = Hitbox(x, y, offsetX, offsetY, width, height);
}

const sf::Vector2f &Entity::getPosition() const {
    if (hitbox) {
        return hitbox->getPosition();
    }
    return sprite.getPosition();
}

void Entity::setPosition(const float &x, const float &y) {
    sprite.setPosition(x, y);
    if (hitbox) {
        hitbox->setPosition(sprite.getPosition().x, sprite.getPosition().y);
    }
}

sf::FloatRect Entity::getGlobalBounds() const {
    if (hitbox) {
        return hitbox->getGlobalBounds();
    }
    return sprite.getGlobalBounds();
}

sf::Vector2u Entity::getGridPosition(const int &gridSize) const {
    return {static_cast<unsigned>((sprite.getPosition().x + sprite.getLocalBounds().width / 2) / static_cast<float>(gridSize)),
            static_cast<unsigned>((sprite.getPosition().y + sprite.getLocalBounds().height / 2) / static_cast<float>(gridSize))};
}

const float &Entity::getMovementSpeed() const {
    return movementSpeed;
}

float &Entity::getMovementSpeed() {
    return movementSpeed;
}

const sf::Vector2f &Entity::getVelocity() const {
    return velocity;
}

void Entity::stopVelocityX() {
    velocity.x = 0.f;
}

void Entity::stopVelocityY() {
    velocity.y = 0.f;
}

const sf::Sprite &Entity::getSprite() const {
    return sprite;
}

float Entity::rotation() const {
    return sprite.getRotation();
}

void Entity::scaleSprite(sf::Vector2f scale){
	this->sprite.scale(scale);
}

void Entity::setSpritePosition(sf::Vector2f position){
	this->sprite.setPosition(position);
}
#include "Entity.h"


Entity::Entity() {
    hitbox = std::nullopt;
    movementSpeed = 0.f;
}

void Entity::createHitbox(const sf::Vector2f &position, const sf::Vector2f &offset, const sf::Vector2f &size) {
    hitbox = Hitbox(position, offset, size);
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

sf::Vector2i Entity::getGridPosition(const int &gridSize) const {
    return {static_cast<int>((sprite.getPosition().x + sprite.getLocalBounds().width / 2) / static_cast<float>(gridSize)),
            static_cast<int>((sprite.getPosition().y + sprite.getLocalBounds().height / 2) / static_cast<float>(gridSize))};
}

const sf::FloatRect &Entity::getLastPosition() const {
    return lastPosition;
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

void Entity::scaleSprite(sf::Vector2f scale){
	this->sprite.scale(scale);
}

void Entity::setSpritePosition(sf::Vector2f position){
	this->sprite.setPosition(position);
}

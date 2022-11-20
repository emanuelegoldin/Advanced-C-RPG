#include "Entity.h"

#include <memory>

Entity::Entity() {
    hitbox = nullptr;
}

Entity::Entity(const config::Config& initialValues, ResourceLoader& loader)
    : movementSpeed(initialValues.value<float>({ "entity", "movement_speed" })),
      sprite(loader.getTexture(initialValues.value<std::string>({ "entity", "texture" }),
                               initialValues.value<sf::IntRect>({ "entity", "texture_area" }))),
      hitbox{ nullptr } {}

void Entity::createHitbox(sf::Sprite& spriteRef, float offsetX, float offsetY, float width,
                          float height) {
    hitbox = std::make_unique<Hitbox>(spriteRef, offsetX, offsetY, width, height);
}

const sf::Vector2f& Entity::getPosition() const {
    return sprite.getPosition();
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

void Entity::scaleSprite(sf::Vector2f scale) {
    this->sprite.scale(scale);
}

void Entity::setSpritePosition(sf::Vector2f position) {
    this->sprite.setPosition(position);
}
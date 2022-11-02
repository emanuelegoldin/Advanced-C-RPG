#include "Entity.h"

Entity::Entity()
{
	this->movementSpeed = 100.f;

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

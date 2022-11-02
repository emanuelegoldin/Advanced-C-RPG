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

Hitbox *Entity::getHitbox() const {
    return hitbox;
}

void Entity::createHitbox(sf::Sprite& sprite, float offsetX, float offsetY, float width, float height) {
    this->hitbox = new Hitbox(sprite, offsetX, offsetY, width, height);
}

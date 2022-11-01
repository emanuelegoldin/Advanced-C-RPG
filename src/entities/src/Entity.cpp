#include "Entity.h"

Entity::Entity()
{
	this->movementSpeed = 100.f;
}

Entity::~Entity()
{
}

void Entity::scaleSprite(sf::Vector2f scale){
	this->sprite.scale(scale);
}

void Entity::setSpritePosition(sf::Vector2f position){
	this->sprite.setPosition(position);
}
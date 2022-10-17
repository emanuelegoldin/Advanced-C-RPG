#include "Player.h"

Player::Player()
	: Entity()
{
	this->movementSpeed = 100.f;

	if (this->texture.loadFromFile("assets/characters/player.png", sf::IntRect(0, 0, 40, 40))) {
		this->sprite.setTexture(this->texture);
	}
}

Player::~Player()
{
}

void Player::update(const float& dTime)
{
}

void Player::render(sf::RenderTarget* target)
{
	target->draw(this->sprite);
}

void Player::move(const float x, const float y, const float& dTime)
{
	this->sprite.move(x * this->movementSpeed * dTime, y * this->movementSpeed * dTime);
}
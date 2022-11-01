#include "Player.h"

#include "ResourcePath.h"

Player::Player()
	: Entity()
{
	this->movementSpeed = 100.f;

	const ResourcePath asset_path("assets/characters/player.png");
	if (this->texture.loadFromFile(asset_path.path().string(), sf::IntRect(0, 0, 40, 50))) {
		this->sprite.setTexture(this->texture);
	}
}

Player::~Player()
{
}

void Player::update(const float& dTime)
{
    this->updateMovement(dTime);
}

void Player::render(sf::RenderTarget& target)
{
	target.draw(this->sprite);
}

void Player::move(const float x, const float y, const float& dTime)
{
	this->sprite.move(x * this->movementSpeed * dTime, y * this->movementSpeed * dTime);
}

void Player::updateMovement(const float& dTime)
{
    if (this->moveLeft)
    {
        if (this->orientationIsRight)
        {
            this->sprite.setOrigin({ this->sprite.getLocalBounds().width, 0 });
            this->sprite.scale({ -1, 1 });
            this->orientationIsRight = false;
        }
        this->move(-1.f, 0.f, dTime);
    }
    if (this->moveRight)
    {
        if (!this->orientationIsRight)
        {
            this->sprite.setOrigin({ 0, 0 });
            this->sprite.scale({ -1, 1 });
            this->orientationIsRight = true;
        }
        this->move(1.f, 0.f, dTime);
    }
    if (this->moveUp)
    {
        this->move(0.f, -1.f, dTime);
    }
    if (this->moveDown)
    {
        this->move(0.f, 1.f, dTime);
    }
}
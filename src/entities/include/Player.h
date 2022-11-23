#ifndef PLAYER_H
#define PLAYER_H

#include "CollidableEntity.h"

class Player :
    public CollidableEntity
{
private:
    bool orientationIsRight = true;

    sf::Vector2f calculateVelocity(sf::Time dTime);
    bool isIdle() const;
    void initAnimations();

public:
    Player();

    bool moveRight = false;
    bool moveLeft = false;
    bool moveUp = false;
    bool moveDown = false;

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget &target) override;
    void move(sf::Time dTime) override;
};

#endif

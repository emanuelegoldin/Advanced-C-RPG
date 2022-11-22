#ifndef PLAYER_H
#define PLAYER_H

#include "CollidableEntity.h"

class Player :
    public CollidableEntity
{
private:
    bool orientationIsRight = true;
    sf::FloatRect nextPosition;

    sf::Vector2f calculateVelocity(const float &dTime);
    bool isIdle();
    void initAnimations();

public:
    Player();

    bool moveRight = false;
    bool moveLeft = false;
    bool moveUp = false;
    bool moveDown = false;

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget &target) override;
    void renderHitbox(sf::RenderTarget &target);
    void move(sf::Time dTime) override;
};

#endif

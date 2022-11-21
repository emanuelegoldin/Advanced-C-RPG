#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"

class Player :
    public Entity
{
private:
    bool orientationIsRight = true;
    bool isIdle();
    void initAnimations();

public:
    Player();

    bool moveRight = false;
    bool moveLeft = false;
    bool moveUp = false;
    bool moveDown = false;

    void update(const sf::Time &dTime) override;
    void render(sf::RenderTarget &target) override;
    void move(float x, float y, const sf::Time &dTime) override;
    void setPosition(float x, float y);
    void updateMovement(const sf::Time &dTime);
};

#endif

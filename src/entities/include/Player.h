#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"

class Player :
    public Entity
{
private:
    bool orientationIsRight = true;
    sf::FloatRect nextPosition;

public:
    Player();

    bool moveRight = false;
    bool moveLeft = false;
    bool moveUp = false;
    bool moveDown = false;

    void update(const float &dTime) override;
    void render(sf::RenderTarget &target) override;
    void renderHitbox(sf::RenderTarget &target);
    void updateVelocity(const float &dTime) override;
    void move(const float &dTime) override;
    const sf::FloatRect &getNextPositionBounds();
};

#endif

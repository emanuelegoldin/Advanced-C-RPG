#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"

class Player :
    public Entity
{
private:
    sf::Texture texture;
    sf::Sprite sprite;
    float movementSpeed;
    bool orientationIsRight = true;

public:
    Player();
    ~Player();

    bool moveRight = false;
    bool moveLeft = false;
    bool moveUp = false;
    bool moveDown = false;

    void update(const float& dTime);
    void render(sf::RenderTarget& target);
    void move(const float x, const float y, const float& dTime);
    void setPosition(const float x, const float y);
    void updateMovement(const float& dTime);
};

#endif

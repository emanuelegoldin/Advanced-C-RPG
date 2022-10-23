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

public:
    Player();
    ~Player();

    void update(const float& dTime);
    void render(sf::RenderTarget& target);
    void move(const float x, const float y, const float& dTime);
};

#endif

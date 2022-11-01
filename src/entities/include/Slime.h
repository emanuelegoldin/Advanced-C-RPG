#ifndef SLIME_H
#define SLIME_H

#include "Entity.h"

class Slime :
    public Entity
{
private:
    sf::Texture texture;

public:
    Slime();
    ~Slime();

    void update(const float& dTime);
    void render(sf::RenderTarget& target);
    void move(const float x, const float y, const float& dTime){
        (void)x;
        (void)y;
        (void)dTime;
    };
    void updateMovement(const float& dTime){(void)dTime;};
};

#endif
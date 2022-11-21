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

    void update(sf::Time dTime);
    void render(sf::RenderTarget& target);
    void move(float x, float y, sf::Time dTime);
    void updateMovement([[maybe_unused]]sf::Time dTime){};
};

#endif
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

    void update(const sf::Time& dTime);
    void render(sf::RenderTarget& target);
    void move(float x, float y, const sf::Time &dTime);
    void updateMovement([[maybe_unused]]const sf::Time& dTime){};
};

#endif
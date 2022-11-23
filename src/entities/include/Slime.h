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

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void move(sf::Time dTime) override;
};

#endif
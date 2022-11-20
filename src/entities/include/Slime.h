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

    void update(const float& dTime) override;
    void render(sf::RenderTarget& target) override;
    void move(const float &dTime) override;
};

#endif
#ifndef SLIME_H
#define SLIME_H

#include "Entity.h"

class Slime : public Entity {
  public:
    uint32_t hp;

  public:
    Slime();
    Slime(const config::Config& initialValues, const ResourceLoader& loader);

    void update(sf::Time dTime);
    void render(sf::RenderTarget& target);
    void move(float x, float y, sf::Time dTime);
    void updateMovement([[maybe_unused]] sf::Time dTime){};
};

#endif
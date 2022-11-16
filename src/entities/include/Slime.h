#ifndef SLIME_H
#define SLIME_H

#include "Entity.h"

class Slime : public Entity {
  private:
    sf::Texture texture;

  public:
    Slime();

    void update(const float& dTime);
    void render(sf::RenderTarget& target);
    void move(const float& x, const float& y, const float& dTime);
    void updateMovement([[maybe_unused]] const float& dTime){};
};

#endif
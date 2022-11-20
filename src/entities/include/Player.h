#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"

class Player : public Entity {
  private:
    bool orientationIsRight = true;

  public:
    Player();
    Player(const config::Config& initialValues, ResourceLoader& loader);

    bool moveRight = false;
    bool moveLeft = false;
    bool moveUp = false;
    bool moveDown = false;

    void update(const float& dTime) override;
    void render(sf::RenderTarget& target) override;
    void move(const float& x, const float& y, const float& dTime) override;
    void setPosition(const float& x, const float& y);
    void updateMovement(const float& dTime);
};

#endif

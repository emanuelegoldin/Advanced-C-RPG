#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"

class Player : public Entity {
  private:
    bool orientationIsRight = true;
    bool isIdle();
    void initAnimations();

  public:
    Player();
    Player(const config::Config& initialValues, ResourceLoader& loader);

    bool moveRight = false;
    bool moveLeft = false;
    bool moveUp = false;
    bool moveDown = false;

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void move(float x, float y, sf::Time dTime) override;
    void setPosition(float x, float y);
    void updateMovement(sf::Time dTime);
};

#endif

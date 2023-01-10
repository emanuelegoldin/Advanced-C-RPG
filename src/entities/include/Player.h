#ifndef PLAYER_H
#define PLAYER_H

#include "CollidableEntity.h"
#include "Inventory.h"

class Player : public CollidableEntity {
  private:
    bool orientationIsRight = true;
    Inventory inventory;

    sf::Vector2f calculateVelocity(sf::Time dTime);
    bool isIdle() const;
    void initAnimations();

  public:
    Player();
    Player(const config::Config& initialValues, const ResourceLoader& loader);

    bool moveRight = false;
    bool moveLeft = false;
    bool moveUp = false;
    bool moveDown = false;

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) const override;
    void move(sf::Time dTime) override;

    Inventory& getInventory();
};

#endif

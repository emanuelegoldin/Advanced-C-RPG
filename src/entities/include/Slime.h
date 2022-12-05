#ifndef SLIME_H
#define SLIME_H

#include "BehaviorTree.h"
#include "Entity.h"

class Slime : public Entity {
  private:
    void initBehavior();

  public:
    uint32_t hp;
    BehaviorTree behavior = {};

  public:
    Slime();
    Slime(const config::Config& initialValues, const ResourceLoader& loader);

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void move(sf::Time dTime) override;
};

#endif
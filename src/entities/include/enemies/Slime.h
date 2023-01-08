#ifndef SLIME_H
#define SLIME_H

#include <memory>

#include "BehavioralEnemy.h"

class Slime : public BehavioralEnemy {
  public:
    Slime(const config::Config& initialValues, const ResourceLoader& loader);

    void update(sf::Time dtime) override;
    void render(sf::RenderTarget& target) override;
    void move(sf::Time dTime) override;

  private:
    void initBehavior();
};

#endif
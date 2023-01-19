#pragma once

#include <memory>

#include "BehavioralEnemy.h"

class Slime : public BehavioralEnemy {
  public:
    Slime(const config::Config& initialValues, const ResourceLoader& loader,
          SfxService& sfxService);

    void update(sf::Time dtime) override;
    void render(sf::RenderTarget& target) const override;
    void move(sf::Time dTime) override;

  private:
    void initBehavior();
};

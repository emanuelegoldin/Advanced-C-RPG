#pragma once

#include <memory>

#include "BehavioralEnemy.h"

class MidBoss : public BehavioralEnemy {
  public:
    MidBoss(const config::Config& initialValues, const ResourceLoader& loader,
            const SfxService& sfxService);

    void update(sf::Time dtime) override;
    void render(sf::RenderTarget& target) const override;
    void move(sf::Time dTime) override;

  private:
    void initBehavior();
};
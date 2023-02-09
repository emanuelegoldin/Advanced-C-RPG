#pragma once

#include <memory>

#include "BehavioralEnemy.h"

class FinalBoss : public BehavioralEnemy {
  public:
    FinalBoss(const config::Config& initialValues, const ResourceLoader& loader,
              const SfxService& sfxService);

    void update(sf::Time dtime) override;
    void render(sf::RenderTarget& target) const override;
    void move(sf::Time dTime) override;

  private:
    void initBehavior();
};
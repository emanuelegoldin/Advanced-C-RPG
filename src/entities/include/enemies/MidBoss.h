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

    virtual void startCombat() override;
    virtual void finishCombat() override;

  private:
    void initBehavior();
    uint32_t plain_shield_ = 0;
};
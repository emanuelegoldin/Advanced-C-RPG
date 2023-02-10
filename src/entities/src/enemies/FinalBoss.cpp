#include "enemies/FinalBoss.h"

#include "Node.h"
#include "enemies/behaviors/entity/FinalBossBehavior.h"

FinalBoss::FinalBoss(const config::Config& initialValues, const ResourceLoader& loader,
                     const SfxService& sfxService)
    : BehavioralEnemy(initialValues, loader, sfxService) {
    initBehavior();
}

void FinalBoss::render(sf::RenderTarget& target) const {
    target.draw(this->sprite);
}

void FinalBoss::update(sf::Time dtime) {
    if (isAnimationActive()) {
        updateAnimation(dtime, "idle");
    }
}

void FinalBoss::move([[maybe_unused]] sf::Time dTime) {}

void FinalBoss::initBehavior() {
    combat_behaviors.setRoot(std::move(FinalBossBehavior::generateCombatBehavior()));
}
#include "enemies/MidBoss.h"

#include "Node.h"
#include "enemies/behaviors/entity/MidBossBehavior.h"

MidBoss::MidBoss(const config::Config& initialValues, const ResourceLoader& loader,
                 const SfxService& sfxService)
    : BehavioralEnemy(initialValues, loader, sfxService) {
    scaleSprite({ 3.f, 3.f });
    initBehavior();
}

void MidBoss::render(sf::RenderTarget& target) const {
    target.draw(this->sprite);
}

void MidBoss::update(sf::Time dtime) {
    if (isAnimationActive()) {
        if (isDefeated()) {
            if (updateAnimation(dtime, "defeated").isAnimationTerminated)
                disableAnimation();
        } else
            updateAnimation(dtime, "idle");
    }
}

void MidBoss::move([[maybe_unused]] sf::Time dTime) {}

void MidBoss::initBehavior() {
    combat_behaviors.setRoot(std::move(MidBossBehavior::generateCombatBehavior()));
}

void MidBoss::startCombat() {
    plain_shield_ = getShieldScore();
    Enemy::startCombat();
}

void MidBoss::finishCombat() {
    setShieldScore(plain_shield_);
    Enemy::finishCombat();
}
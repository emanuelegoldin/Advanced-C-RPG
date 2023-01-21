#include "enemies/Slime.h"

#include "Node.h"
#include "enemies/behaviors/entity/SlimeBehavior.h"

Slime::Slime(const config::Config& initialValues, const ResourceLoader& loader)
    : BehavioralEnemy(initialValues, loader) {
    initBehavior();
}

void Slime::render(sf::RenderTarget& target) const {
    target.draw(this->sprite);
}

void Slime::update(sf::Time dtime) {
    if (isAnimationActive()) {
        if (isDefeated())
            updateAnimationOnce(dtime, "defeated", true);
        else
            updateAnimation(dtime, "idle");
    }
}

void Slime::move([[maybe_unused]] sf::Time dTime) {}

void Slime::initBehavior() {
    combat_behaviors.setRoot(std::move(generateCombatBehavior()));
}

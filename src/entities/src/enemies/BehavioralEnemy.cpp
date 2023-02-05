#include "enemies/BehavioralEnemy.h"

// BehavioralEnemy::BehavioralEnemy() : Enemy() {}

BehavioralEnemy::BehavioralEnemy(const config::Config& initialValues, const ResourceLoader& loader,
                                 const SfxService& sfxService)
    : Enemy(initialValues, loader, sfxService) {}

void BehavioralEnemy::finishCombat() {
    CombatBehavior& behavior = combat_behaviors.currentAction().value();
    behavior.onCombatEnd(*this);
    combat_behaviors.reset();
}

void BehavioralEnemy::chooseCombatAction(const CollidableEntity& target) {
    CombatContext context{ .source = *this, .target = target };
    combat_behaviors.chooseAction(context);
}

uint32_t BehavioralEnemy::getInitiative() {
    CombatBehavior& behavior = combat_behaviors.currentAction().value();
    return behavior.getInitiative();
}

const std::string& BehavioralEnemy::getCombatActionName() const {
    CombatBehavior& behavior = combat_behaviors.currentAction().value();
    return behavior.getActionName();
}

CombatResult BehavioralEnemy::performCombatAction(CollidableEntity& target) {
    CombatBehavior& behavior = combat_behaviors.currentAction().value();
    playSfx("human_jump_1");
    return behavior.execute(*this, target);
}

void BehavioralEnemy::chooseWorldAction() {
    WorldContext context;
    world_behaviors.chooseAction(context);
}

void BehavioralEnemy::performWorldAction() {
    WorldBehavior& behavior = world_behaviors.currentAction().value();
    (void)behavior;
}

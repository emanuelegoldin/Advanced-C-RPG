#include "enemies/Enemy.h"

#include <fmt/core.h>

Enemy::Enemy(const config::Config& initialValues, const ResourceLoader& loader,
             const SfxService& sfxService)
    : CollidableEntity(initialValues, loader, sfxService) {}

bool Enemy::isInCombat() const {
    return in_combat_;
}

void Enemy::setInCombat(bool in_combat) {
    in_combat_ = in_combat;
}

bool Enemy::isDefeated() const {
    return !isAlive();
}

bool Enemy::isOnMap() const {
    return isAlive();
}

void Enemy::startCombat() {
    setInCombat(true);
}

void Enemy::finishCombat() {
    setInCombat(false);
}

void Enemy::chooseCombatAction([[maybe_unused]] const CollidableEntity& player) {}

const std::string& Enemy::getCombatActionName() const {
    return Enemy::deafult_combat_action;
}

CombatResult Enemy::performCombatAction(CollidableEntity& target) {
    uint32_t attack_value = getBaseAttackValue();
    uint32_t dealt_damage = target.receiveDamage(attack_value);
    return { .action_name = getCombatActionName(),
             .action_result = fmt::format("The {} attacks with {} and inflicts {} damage.",
                                          getName(), attack_value, dealt_damage) };
}

void Enemy::chooseWorldAction() {}

void Enemy::performWorldAction() {}

void Enemy::setQuestId(uint32_t questId) {
    quest_id_ = questId;
}

uint32_t Enemy::getQuestId() {
    return quest_id_;
}

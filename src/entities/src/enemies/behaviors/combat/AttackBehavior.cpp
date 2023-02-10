#include "enemies/behaviors/combat/AttackBehavior.h"

#include <fmt/core.h>

AttackBehavior::AttackBehavior(const std::string& name, uint32_t initiative)
    : CombatBehavior(name, initiative), gen_(std::random_device()()),
      dist_(0.0, 1.0), attack_modifier{ 0 }, accuracy{ 0.0f }, crit_chance{ 0.0f },
      crit_multiplier{ 2 } {}

bool AttackBehavior::didEventOccur(float chance) {
    return dist_(gen_) < chance;
}

CombatResult AttackBehavior::execute(CollidableEntity& source, CollidableEntity& target) {
    bool missed = didEventOccur(1.0f - accuracy);
    if (missed) {
        return { .action_name = getActionName(),
                 .action_result = fmt::format("The {} missed.", source.getName()) };
    }

    uint32_t damage = source.getBaseAttackValue() + attack_modifier;
    bool is_critical = didEventOccur(crit_chance);
    if (is_critical) {
        damage *= crit_multiplier;
    }

    uint32_t dealt_damage = target.receiveDamage(damage);

    return { .action_name = getActionName(),
             .action_result = fmt::format("{}The {} performs attack {} and deals {} damage.",
                                          ((is_critical) ? "A critical hit!\n" : ""),
                                          source.getName(), damage, dealt_damage) };
}

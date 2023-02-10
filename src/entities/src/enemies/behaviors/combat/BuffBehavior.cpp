#include "enemies/behaviors/combat/BuffBehavior.h"

#include <fmt/core.h>

BuffBehavior::BuffBehavior(const std::string& name, uint32_t initiative)
    : CombatBehavior(name, initiative), heal_amount(0), shield_amount(0),
      is_permanent_shield(false) {}

CombatResult BuffBehavior::execute(CollidableEntity& source, [[maybe_unused]] CollidableEntity& target) {
    count++;
    source.setHp(source.getHp() + heal_amount);

    if (shield_amount > 0) {
        if (is_permanent_shield || count == 1) {
            source.setShieldScore(source.getShieldScore() + shield_amount);
        } else {
            source.setShieldScore(source.getShieldScore() - shield_amount);
        }
    }

    return { .action_name = getActionName(), .action_result = buildActionMessage(source) };
}

void BuffBehavior::onCombatEnd(CollidableEntity& source) {
    // reset temporary shield on combat end if the combat ended on this action
    if (!is_permanent_shield && count == 1) {
        source.setShieldScore(source.getShieldScore() - shield_amount);
    }
}

bool BuffBehavior::isFinished(uint32_t execution_count) {
    uint32_t duration = (shield_amount > 0 && !is_permanent_shield) ? 2 : 1;
    return execution_count >= duration;
}

void BuffBehavior::reset() {
    count = 0;
}

std::string BuffBehavior::buildActionMessage(const CollidableEntity& source) const {
    if (heal_amount > 0 && shield_amount > 0) {
        return fmt::format("{}\n{}", buildHealMessage(source), buildShieldMessage(source));
    } else {
        return fmt::format("{}", (heal_amount > 0) ? buildHealMessage(source)
                                                   : buildShieldMessage(source));
    }
}

std::string BuffBehavior::buildHealMessage(const CollidableEntity& source) const {
    if (heal_amount > 0) {
        return fmt::format("The {} heals by {}.", source.getName(), heal_amount);
    }
    return "";
}

std::string BuffBehavior::buildShieldMessage(const CollidableEntity& source) const {
    if (!is_permanent_shield) {
        if (count == 1) {
            return fmt::format("The {} temporarily gains +{} shield.", source.getName(),
                               shield_amount);
        } else {
            return fmt::format("The {}'s shield buff expired.", source.getName());
        }
    }

    return fmt::format("The {} permanently gains +{} shield.", source.getName(), shield_amount);
}

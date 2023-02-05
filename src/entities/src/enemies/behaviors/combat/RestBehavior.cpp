#include "enemies/behaviors/combat/RestBehavior.h"

#include <fmt/core.h>

CombatResult RestBehavior::execute(CollidableEntity& source, [[maybe_unused]] CollidableEntity& target) {
    return { .action_name = getActionName(),
             .action_result = fmt::format("The {} rests.", source.getName()) };
}

#include "enemies/behaviors/combat/RestBehavior.h"

#include <fmt/core.h>

CombatResult RestBehavior::execute(Entity& source, [[maybe_unused]] Entity& target) {
    return { .action_name = getActionName(),
             .action_result = fmt::format("The {} rests.", source.getName()) };
}

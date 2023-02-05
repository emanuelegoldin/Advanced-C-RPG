#pragma once

#include "Node.h"
#include "enemies/behaviors/combat/CombatBehavior.h"
#include "enemies/behaviors/combat/CombatContext.h"
#include "enemies/behaviors/world/WorldBehavior.h"
#include "enemies/behaviors/world/WorldContext.h"

#include <array>
#include <random>
#include <unordered_map>
#include <utility>

#include <fmt/core.h>

#include "enemies/behaviors/combat/AttackBehavior.h"
#include "enemies/behaviors/combat/BuffBehavior.h"
#include "enemies/behaviors/combat/RestBehavior.h"

namespace behavior {
template <class BehaviorType>
static std::unique_ptr<Node<CombatBehavior, CombatContext>>
toCombatNode(const BehaviorType& behavior) {
    std::unique_ptr<CombatBehavior> action = std::make_unique<BehaviorType>(behavior);
    return std::make_unique<Node<CombatBehavior, CombatContext>>(std::move(action));
}

template <typename T, size_t num_choices>
static T chooseRandom(std::array<std::pair<float, T>, num_choices> choices, float random_value) {
    float offset = 0.0;

    for (const auto& [probability, value] : choices) {
        if ((offset) <= random_value && (offset + probability) >= random_value) {
            return value;
        }
        offset += probability;
    }

    return choices.back().second;
}
} // namespace behavior

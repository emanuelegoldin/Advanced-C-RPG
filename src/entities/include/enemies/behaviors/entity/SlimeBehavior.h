#pragma once

#include "Behavior.h"
#include <memory>


class SlimeBehavior {
  public:
    static std::unique_ptr<Node<CombatBehavior, CombatContext>> generateCombatBehavior();

    static std::unique_ptr<Node<WorldBehavior, WorldContext>> generateWorldBehavior();
};

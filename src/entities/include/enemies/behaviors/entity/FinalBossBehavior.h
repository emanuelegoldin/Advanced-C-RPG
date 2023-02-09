#pragma once

#include "Behavior.h"

class FinalBossBehavior {
  public:
    static std::unique_ptr<Node<CombatBehavior, CombatContext>> generateCombatBehavior();
};
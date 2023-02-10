#pragma once

#include "Behavior.h"

class MidBossBehavior {
  public:
    static std::unique_ptr<Node<CombatBehavior, CombatContext>> generateCombatBehavior();
};
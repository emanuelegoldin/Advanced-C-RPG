#pragma once

#include "CombatBehavior.h"

class RestBehavior : public CombatBehavior {
  public:
    RestBehavior(const std::string& name, uint32_t initiative) : CombatBehavior(name, initiative) {}

    CombatResult execute(Entity& source, Entity& target) override;
};

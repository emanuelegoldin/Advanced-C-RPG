#pragma once

#include <random>

#include "CombatBehavior.h"

class AttackBehavior : public CombatBehavior {
  private:
    std::mt19937 gen_;
    std::uniform_real_distribution<> dist_;

    bool didEventOccur(float chance);

  public:
    uint32_t attack_modifier;
    float accuracy;
    float crit_chance;
    uint32_t crit_multiplier;

    AttackBehavior(const std::string& name, uint32_t initiative);

    CombatResult execute(CollidableEntity& source, CollidableEntity& target) override;
};

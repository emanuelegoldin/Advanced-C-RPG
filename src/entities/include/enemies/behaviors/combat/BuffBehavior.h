#pragma once

#include "CombatBehavior.h"

class BuffBehavior : public CombatBehavior {
  private:
    uint32_t count = 0;

    std::string buildHealMessage(const Entity& source) const;
    std::string buildShieldMessage(const Entity& source) const;
    std::string buildActionMessage(const Entity& source) const;

  public:
    uint32_t heal_amount;
    uint32_t shield_amount;
    bool is_permanent_shield;

    BuffBehavior(const std::string& name, uint32_t initiative);

    CombatResult execute(Entity& source, Entity& target) override;
    void onCombatEnd(Entity& source) override;
    bool isFinished(uint32_t execution_count) override;
    void reset() override;
};

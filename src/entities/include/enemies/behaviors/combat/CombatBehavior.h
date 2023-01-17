#pragma once

#include "CombatContext.h"
#include "CombatResult.h"

class CombatBehavior {
  private:
    const std::string action_name_;
    const uint32_t initiative_;

  public:
    CombatBehavior() : action_name_(""), initiative_{ 0 } {}
    CombatBehavior(const std::string& name, uint32_t initiative)
        : action_name_(name), initiative_(initiative) {}

    virtual CombatResult execute(Entity& source, Entity& target) = 0;

    virtual void reset() {}
    virtual uint32_t nextIndex([[maybe_unused]] const CombatContext& info) { return 0; };
    virtual bool isConditional() { return false; };
    virtual bool isFinished(uint32_t execution_count) { return execution_count > 0; };

    const std::string& getActionName() const { return action_name_; }
    uint32_t getInitiative() const { return initiative_; }
};
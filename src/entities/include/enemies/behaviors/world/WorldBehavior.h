#pragma once

#include <cstdint>

#include "WorldContext.h"

class WorldBehavior {
  public:
    void reset(){};
    uint32_t nextIndex([[maybe_unused]] const WorldContext& info) { return 0; };
    bool isConditional() { return false; };
    bool isFinished(uint32_t execution_count) const { return execution_count >= 1; }
};

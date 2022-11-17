#pragma once

#include <cstdint>

enum class StateStatus : uint32_t {
    RUNNING,     // State is currently running
    POP,         // State is finished => pop it
    PUSH,        // Push new state
    POP_AND_PUSH // State is finished & New state should be pushed
};

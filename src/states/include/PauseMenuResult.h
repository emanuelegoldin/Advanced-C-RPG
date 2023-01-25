#pragma once
#include "Save.h"

enum class PauseMenuAction : uint32_t { Continue, Save, Load, Quit };

struct PauseMenuResult {
    PauseMenuAction action;
    std::optional<Save> target_save;
};
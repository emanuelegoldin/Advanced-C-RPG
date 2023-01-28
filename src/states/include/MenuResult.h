#pragma once
#include "Save.h"

enum class MenuAction : uint32_t { Continue, Save, Load, Quit };

struct MenuResult {
    MenuAction action;
    std::optional<Save> target_save;
};
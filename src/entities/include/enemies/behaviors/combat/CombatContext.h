#pragma once

#include "Entity.h"

struct CombatContext {
    const Entity& source;
    const Entity& target;
};
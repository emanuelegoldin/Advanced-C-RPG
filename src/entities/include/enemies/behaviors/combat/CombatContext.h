#pragma once

#include "CollidableEntity.h"

struct CombatContext {
    const CollidableEntity& source;
    const CollidableEntity& target;
};
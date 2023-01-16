#pragma once

#include <memory>

#include "Node.h"

#include "enemies/behaviors/combat/CombatBehavior.h"
#include "enemies/behaviors/combat/CombatContext.h"

#include "enemies/behaviors/world/WorldBehavior.h"
#include "enemies/behaviors/world/WorldContext.h"

std::unique_ptr<Node<CombatBehavior, CombatContext>> generateCombatBehavior();

std::unique_ptr<Node<WorldBehavior, WorldContext>> generateWorldBehavior();

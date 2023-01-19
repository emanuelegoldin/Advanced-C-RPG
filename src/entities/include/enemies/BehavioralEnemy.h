#pragma once

#include "Enemy.h"

#include "BehaviorTree.h"

#include "behaviors/combat/CombatBehavior.h"
#include "behaviors/combat/CombatContext.h"

#include "behaviors/world/WorldBehavior.h"
#include "behaviors/world/WorldContext.h"

class BehavioralEnemy : public Enemy {
  protected:
    BehaviorTree<CombatBehavior, CombatContext> combat_behaviors;
    BehaviorTree<WorldBehavior, WorldContext> world_behaviors;

  public:
    //    BehavioralEnemy();
    BehavioralEnemy(const config::Config& initialValues, const ResourceLoader& loader,
                    SfxService& sfxService);

    void finishCombat() override;

    void chooseCombatAction(const Entity& target) override;
    uint32_t getInitiative() override;

    const std::string& getCombatActionName() const override;
    CombatResult performCombatAction(Entity& target) override;

    void chooseWorldAction() override;
    void performWorldAction() override;
};

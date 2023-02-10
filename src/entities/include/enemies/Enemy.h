#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>

#include "CollidableEntity.h"
#include "CombatResult.h"

class Enemy : public CollidableEntity {
  private:
    bool in_combat_;

    static inline const std::string deafult_combat_action{ "basic_attack" };

  protected:
    void setInCombat(bool in_combat);

public:
    Enemy(const config::Config& initialValues, const ResourceLoader& loader,
          const SfxService& sfxService);

    bool isInCombat() const;
    bool isDefeated() const;
    bool isOnMap() const override;

    virtual void startCombat();
    virtual void finishCombat();

    virtual void chooseCombatAction(const CollidableEntity& player);
    virtual const std::string& getCombatActionName() const;
    virtual CombatResult performCombatAction(CollidableEntity& target);

    virtual void chooseWorldAction();
    virtual void performWorldAction();
};

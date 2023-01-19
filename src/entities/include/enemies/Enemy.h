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
    bool show_on_map_ = true;

    static inline const std::string deafult_combat_action{ "basic_attack" };

  protected:
    void setInCombat(bool in_combat);

  public:
    //    Enemy();
    Enemy(const config::Config& initialValues, const ResourceLoader& loader,
          SfxService& sfxService);

    bool isInCombat() const;
    bool isDefeated() const;
    bool isOnMap() const;
    void setShowOnMap();

    virtual void startCombat();
    virtual void finishCombat();

    virtual void chooseCombatAction(const Entity& player);
    virtual const std::string& getCombatActionName() const;
    virtual CombatResult performCombatAction(Entity& target);

    virtual void chooseWorldAction();
    virtual void performWorldAction();
};

#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <utility>

#include "CollidableEntity.h"
#include "CombatResult.h"
#include "Inventory.h"

class Player : public CollidableEntity {
  public:
    enum class CombatAction : uint32_t { None, Fight, Run };

  private:
    bool orientationIsRight = true;
    bool isInZone1 = false;
    Inventory inventory;
    CombatAction combat_action_;

    sf::Vector2f calculateVelocity(sf::Time dTime);
    bool isIdle() const;
    void initAnimations();

  public:
    Player(const config::Config& initialValues, const ResourceLoader& loader,
           const SfxService& sfxService);

    bool moveRight = false;
    bool moveLeft = false;
    bool moveUp = false;
    bool moveDown = false;

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) const override;
    void move(sf::Time dTime) override;

    Inventory& getInventory();

    void setIdle();
    void setIsInZone1(bool newValue);

    void setCombatAction(CombatAction action);
    std::pair<uint32_t, CombatAction> getCombatAction() const;

    CombatResult performCombatAction(Entity& target);

    void saveTo(config::ConfigTable& table) const override;
    void loadFrom(const config::ConfigTable& table) override;
};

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
    enum class AnimationType : uint32_t { None, Idle, Attack, Move };

  private:
    bool orientationIsRight = true;
    bool is_in_zone_1_ = false;
    Inventory inventory;
    CombatAction combat_action_;
    AnimationType animation_;
    uint32_t max_hp_;
    uint32_t level_;
    uint32_t experience_until_next_level_;

    sf::Vector2f calculateVelocity(sf::Time dTime);
    bool isIdle() const;
    bool isAttacking() const;
    bool isMoving() const;

    static inline const std::string attack_animation_ = "attack";
    static inline const std::string idle_animation_ = "idle";
    static inline const std::string move_animation_ = "move";
    static inline const std::string death_animation_ = "die";

    static inline const uint32_t level_up_hp_increment = 5;

    void levelUp();

  public:
    Player(const config::Config& initialValues, const ResourceLoader& loader,
           const SfxService& sfxService);
    virtual ~Player() {}

    bool moveRight = false;
    bool moveLeft = false;
    bool moveUp = false;
    bool moveDown = false;

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) const override;
    void move(sf::Time dTime) override;

    Inventory& getInventory();

    void setIdle();
    void setAttack();
    void setIsInZone1(bool newValue);

    void setCombatAction(CombatAction action);
    std::pair<uint32_t, CombatAction> getCombatAction() const;

    CombatResult performCombatAction(CollidableEntity& target);

    void incrementHp(uint32_t increment);
    void decrementHp(uint32_t decrement);
    void incrementShieldScore(uint32_t increment);
    void decrementShieldScore(uint32_t decrement);
    void incrementBaseAttackValue(uint32_t increment);
    void decrementBaseAttackValue(uint32_t decrement);
    void heal(uint32_t healing_factor);
    bool canHeal() const;

    void saveTo(config::ConfigTable& table) const override;
    void loadFrom(const config::ConfigTable& table) override;
    void gainExpPoints(uint32_t exp_points);
    uint32_t getLevel() const;
    uint32_t getExpUntilNextLevel() const;
    uint32_t getCurrentMaxHp() const;

    bool isInZone1() const;
    void faceLeft();
    void faceRight();
};

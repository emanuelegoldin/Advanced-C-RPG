#ifndef PLAYER_H
#define PLAYER_H

#include <cstdint>
#include <functional>
#include <optional>
#include <utility>

#include "CollidableEntity.h"
#include "CombatResult.h"

class Player : public CollidableEntity {
  public:
    enum class CombatAction : uint32_t { None, Fight, Run };

  private:
    bool orientationIsRight = true;
    CombatAction combat_action_;

    sf::Vector2f calculateVelocity(sf::Time dTime);
    bool isIdle() const;
    void initAnimations();

  public:
    Player();
    Player(const config::Config& initialValues, const ResourceLoader& loader);

    bool moveRight = false;
    bool moveLeft = false;
    bool moveUp = false;
    bool moveDown = false;

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void move(sf::Time dTime) override;

    void setIdle();

    void setCombatAction(CombatAction action);
    std::pair<uint32_t, CombatAction> getCombatAction() const;

    CombatResult performCombatAction(Entity& target);
};

#endif

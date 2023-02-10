#pragma once

#include "Entity.h"
#include "Hitbox.h"

#include "Config.h"
#include "ResourceLoader.h"

class CollidableEntity : public Entity {
protected:
    uint32_t hp;
    uint32_t base_attack_value;
    uint32_t shield_score;
    uint32_t base_initiative;
    uint32_t experience;
    float movementSpeed;
    Hitbox hitbox;

public:
    CollidableEntity([[maybe_unused]] const config::Config& initialValues,
                     [[maybe_unused]] const ResourceLoader& loader, const SfxService& sfxService);
    virtual ~CollidableEntity() {}

    void initHitbox(sf::Vector2f position, sf::Vector2f offset, sf::Vector2f size);
    void renderHitbox(sf::RenderTarget& target);

    sf::Vector2f getPosition() const override;
    void setPosition(float x, float y) override;
    void setPosition(sf::Vector2f position) override;
    sf::FloatRect getGlobalBounds() const override;

    uint32_t getHp() const;
    uint32_t getBaseAttackValue() const;
    uint32_t getShieldScore() const;
    virtual bool isAlive() const;

    float getMovementSpeed() const;
    void setMovementSpeed(float speed);

    void setHp(uint32_t new_amount);
    void setShieldScore(uint32_t new_amount);

    virtual uint32_t getInitiative();
    virtual uint32_t getExperience() const;
    virtual uint32_t receiveDamage(uint32_t damage_value);

    void saveTo(config::ConfigTable& target) const override;
    void loadFrom(const config::ConfigTable& config) override;
};

#pragma once

#include "Animation.h"
#include "Config.h"
#include "ResourceLoader.h"
#include "SfxService.h"

#include "Saveable.h"

class Entity : public Saveable {
  protected:
    bool animate_ = true;
    float movementSpeed;
    sf::FloatRect lastPosition;
    sf::Sprite sprite;
    std::unordered_map<std::string, Animation> animations;
    const SfxService& sfxService;
    sf::Sound sfx;

    void loadAnimations(const std::optional<const config::ConfigTable>& animation_config);
    std::pair<bool, bool> updateAnimation(sf::Time dTime, const std::string& animation);
    std::pair<bool, bool> updateAnimationOnce(sf::Time dTime, const std::string& animation,
                                              bool is_final_animation = false);
    void playSfx(const std::string& sfxName);

  protected:
    const std::string name;
    uint32_t hp;
    uint32_t base_attack_value;
    uint32_t shield_score;
    uint32_t base_initiative;
    uint32_t experience;

  public:
    Entity([[maybe_unused]] const config::Config& initialValues,
           [[maybe_unused]] const ResourceLoader& loader, const SfxService& sfxService);
    virtual ~Entity() = default;

    virtual sf::Vector2f getPosition() const;
    virtual void setPosition(float x, float y);
    virtual void setPosition(sf::Vector2f position);
    virtual sf::FloatRect getGlobalBounds() const;
    sf::Vector2i getGridPosition(int gridSize) const;
    const sf::FloatRect& getLastPosition() const;
    float getMovementSpeed() const;
    void setMovementSpeed(float speed);
    const sf::Sprite& getSprite() const;
    float rotation() const;
    void scaleSprite(sf::Vector2f scale);

    virtual void update(sf::Time dTime) = 0;
    virtual void render(sf::RenderTarget& target) const = 0;
    virtual void move(sf::Time dTime) = 0;

    const std::string& getName() const;
    uint32_t getHp() const;
    uint32_t getBaseAttackValue() const;
    uint32_t getShieldScore() const;
    virtual bool isAlive() const;

    void setHp(uint32_t new_amount);
    void setShieldScore(uint32_t new_amount);

    virtual uint32_t getInitiative();
    virtual uint32_t getExperience() const;
    virtual uint32_t receiveDamage(uint32_t damage_value);
    void disableAnimation();
    void enableAnimation();
    bool isAnimationActive() const;

    virtual void saveTo(config::ConfigTable& target) const override;
    virtual void loadFrom(const config::ConfigTable& config) override;
};

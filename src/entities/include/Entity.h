#ifndef ENTITY_H
#define ENTITY_H

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <stack>

// SFML includes
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

#include "Animation.h"
#include "Config.h"
#include "ResourceLoader.h"

class Entity {
  private:
    bool is_alive_;

  protected:
    float movementSpeed;
    sf::FloatRect lastPosition;
    sf::Sprite sprite;
    std::unordered_map<std::string, Animation> animations;

    void loadAnimations(const std::optional<const config::ConfigTable>& animation_config);
    void updateAnimation(sf::Time dTime, const std::string& animation);

  protected:
    const std::string name;
    uint32_t hp;
    uint32_t base_attack_value;
    uint32_t shield_score;
    uint32_t base_initiative;

  public:
    Entity();
    Entity([[maybe_unused]] const config::Config& initialValues,
           [[maybe_unused]] const ResourceLoader& loader);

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
    virtual void render(sf::RenderTarget& target) = 0;
    virtual void move(sf::Time dTime) = 0;

    const std::string& getName() const;
    uint32_t getHp() const;
    uint32_t getBaseAttackValue() const;
    uint32_t getShieldScore() const;
    bool isAlive() const;

    void setHp(uint32_t new_amount);
    void setShieldScore(uint32_t new_amount);

    virtual uint32_t getInitiative();
    virtual uint32_t receiveDamage(uint32_t damage_value);
};

#endif
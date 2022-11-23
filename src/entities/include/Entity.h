#ifndef ENTITY_H
#define ENTITY_H

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stack>

#include "Animation.h"
#include "Hitbox.h"

// SFML includes
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

#include "Config.h"
#include "ResourceLoader.h"

class Entity {
  protected:
    float movementSpeed;
    sf::Sprite sprite;
    std::unique_ptr<Hitbox> hitbox;
    std::unordered_map<std::string, Animation> animations;

    void loadAnimations(const std::optional<const config::ConfigTable>& animation_config);

  public:
    Entity();
    Entity([[maybe_unused]] const config::Config& initialValues,
           [[maybe_unused]] const ResourceLoader& loader);

    // Component functions
    void createHitbox(sf::Sprite& spriteRef, float offsetX, float offsetY, float width,
                      float height);

    // Functions
    virtual const sf::Vector2f& getPosition() const;
    const float& getMovementSpeed() const;
    float& getMovementSpeed();
    const sf::Sprite& getSprite() const;
    float rotation() const;

    virtual void update(sf::Time dTime) = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual void move(float x, float y, sf::Time dTime) = 0;
    virtual void scaleSprite(sf::Vector2f scale);
    virtual void setSpritePosition(sf::Vector2f position);

    virtual void updateAnimation(sf::Time dTime, const std::string& animation);
};

#endif
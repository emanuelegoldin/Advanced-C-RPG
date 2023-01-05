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
  protected:
    float movementSpeed;
    sf::FloatRect lastPosition;
    sf::Sprite sprite;
    std::unordered_map<std::string, Animation> animations;

    void loadAnimations(const std::optional<const config::ConfigTable>& animation_config);
    void updateAnimation(sf::Time dTime, const std::string& animation);

  public:
    Entity();
    Entity([[maybe_unused]] const config::Config& initialValues,
           [[maybe_unused]] const ResourceLoader& loader);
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
};

#endif
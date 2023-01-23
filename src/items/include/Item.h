#pragma once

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

#include "Config.h"
#include "Inventory.h"
#include "Player.h"
#include "ResourceLoader.h"

#include "Saveable.h"

class Item : public Saveable {
  private:
    const uint32_t itemId;
    const std::string description;
    const std::string effectDescription;
    const sf::Texture texture;
    const sf::IntRect textureArea;
    sf::Sprite sprite;

  protected:
    EquipmentSlot equipmentSlot;

  public:
    Item(const config::ConfigTable& itemConfig, const ResourceLoader& loader);
    virtual ~Item();

    uint32_t getItemId() const;
    const std::string& getItemDescription() const;
    const std::string& getItemEffectDescription() const;
    sf::Sprite& getSprite();
    virtual void useItem(Player& player, Entity& targetEntity);
    virtual void useItem(Player& player);
    virtual void unequipped(Player& player);

    virtual void saveTo(config::ConfigTable& target) const override;
    virtual void loadFrom(const config::ConfigTable& config) override;

    [[nodiscard]] EquipmentSlot getEquipmentSlot() const;
    bool isEquipable() const;
};

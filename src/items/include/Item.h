#ifndef ITEM_H
#define ITEM_H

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
#include "ResourceLoader.h"

#include "Saveable.h"

class Item : public Saveable {
  private:
    const uint32_t itemId;
    const std::string description;
    const sf::Texture texture;
    const sf::IntRect textureArea;

  public:
    Item(const config::ConfigTable& itemConfig, const ResourceLoader& loader);
    virtual ~Item();

    sf::Sprite sprite;

    uint32_t getItemId() const;
    virtual void useItem(Entity& targetEntity);

    virtual void saveTo(config::ConfigTable& target) const override;
    virtual void loadFrom(const config::ConfigTable& config) override;
};

#endif // ITEM_H

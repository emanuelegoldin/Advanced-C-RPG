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
#include "ResourceLoader.h"
#include "Inventory.h"

class Item {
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
};


#endif //ITEM_H

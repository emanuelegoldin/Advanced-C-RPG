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

class Item {
private:
    u_int32_t itemId;
    std::string description;
    sf::Texture texture;

public:
    Item(const config::ConfigTable& itemConfig, const ResourceLoader& loader); // TODO add coords for texture
    ~Item();
    sf::Sprite sprite;
};


#endif //ITEM_H

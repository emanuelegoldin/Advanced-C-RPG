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

class Item {
private:
    u_int32_t itemId;
    std::string description;

public:
    explicit Item(u_int32_t itemId);
    Item(u_int32_t itemId, const sf::Texture& texture);
    ~Item();
    sf::Sprite sprite;
};


#endif //ITEM_H

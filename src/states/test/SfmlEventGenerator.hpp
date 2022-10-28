#pragma once

#include <SFML/Graphics.hpp>

namespace EventGenerator {

    enum class KeyEventType {
        Pressed, Released
    };

    sf::Event generateKeyEvent(sf::Keyboard::Key key, KeyEventType type);
    sf::Event generateKeyPressedEvent(sf::Keyboard::Key key);
    sf::Event generateKeyReleasedEvent(sf::Keyboard::Key key);
};

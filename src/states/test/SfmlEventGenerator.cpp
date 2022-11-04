#include "SfmlEventGenerator.hpp"

sf::Event EventGenerator::generateKeyEvent(sf::Keyboard::Key key, KeyEventType type) {
    sf::Event event;
    event.type = (type == KeyEventType::Pressed) ? sf::Event::EventType::KeyPressed :
                                                   sf::Event::EventType::KeyReleased;
    event.key = { .code = key, .alt = false, .control = false, .shift = false, .system = false };
    return event;
}

sf::Event EventGenerator::generateKeyPressedEvent(sf::Keyboard::Key key) {
    return generateKeyEvent(key, KeyEventType::Pressed);
}

sf::Event EventGenerator::generateKeyReleasedEvent(sf::Keyboard::Key key) {
    return generateKeyEvent(key, KeyEventType::Released);
}

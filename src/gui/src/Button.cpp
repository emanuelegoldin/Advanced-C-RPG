#include "Button.h"

#include <cmath>

Button::Button(sf::Vector2f position, sf::Vector2f dimensions, const std::string& text,
               const sf::Font& font, sf::Color baseColor, sf::Color hoverColor,
               sf::Color activeColor, const sf::Texture& baseTexture,
               const sf::Texture& hoverTexture, const sf::Texture& activeTexture)
    : UiComponent(), baseColor(baseColor), hoverColor(hoverColor), activeColor(activeColor),
      baseTexture(baseTexture), hoverTexture(hoverTexture), activeTexture(activeTexture) {
    shape.setPosition(position);
    shape.setSize(dimensions);

    this->text.setFont(font);
    this->text.setString(text);
    this->text.setFillColor(sf::Color::White);
    this->text.setCharacterSize(std::floor(shape.getSize().y * 0.3));

    // Center text according to shape size
    this->text.setOrigin(
        this->text.getGlobalBounds().width / 2.f + this->text.getLocalBounds().left,
        this->text.getGlobalBounds().height / 2.f + this->text.getLocalBounds().top);
    this->text.setPosition(shape.getPosition().x + (shape.getSize().x / 2.f),
                           shape.getPosition().y + (shape.getSize().y / 2.f));
}

Button::~Button() {}

void Button::update([[maybe_unused]] const sf::Vector2f mousePosView,
                    [[maybe_unused]] const sf::Vector2i mousePosWindow) {
    if (shape.getGlobalBounds().contains(sf::Vector2f(mousePosWindow))) {
        if (!hasBeenPressed) {
            state = ButtonState::Hover;
            shape.setFillColor(hoverColor);
            shape.setTexture(&hoverTexture);
            text.setOrigin(text.getGlobalBounds().width / 2.f + text.getLocalBounds().left,
                           text.getGlobalBounds().height / 2.f + text.getLocalBounds().top -
                               std::floor(shape.getSize().y * 0.03f));
        }
    } else {
        state = ButtonState::Default;
        hasBeenPressed = false;
        shape.setFillColor(baseColor);
        shape.setTexture(&baseTexture);
        text.setOrigin(text.getGlobalBounds().width / 2.f + text.getLocalBounds().left,
                       text.getGlobalBounds().height / 2.f + text.getLocalBounds().top);
    }
}

void Button::render(sf::RenderTarget& target) {
    target.draw(shape);
    target.draw(text);
}

bool Button::isActive() const {
    return state == ButtonState::Active;
}

void Button::resetState() {
    state = ButtonState::Default;
}

void Button::handleEvent(const sf::Event& event) {
    if (state == ButtonState::Hover) {
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            hasBeenPressed = true;
            shape.setFillColor(activeColor);
            shape.setTexture(&activeTexture);
            text.setOrigin(text.getGlobalBounds().width / 2.f + text.getLocalBounds().left,
                           text.getGlobalBounds().height / 2.f + text.getLocalBounds().top -
                               std::floor(shape.getSize().y * 0.1f));
        } else if (event.type == sf::Event::MouseButtonReleased &&
                   event.mouseButton.button == sf::Mouse::Left && hasBeenPressed) {
            state = ButtonState::Active;
        }
    }
}

void Button::resetAfterPress() {
    state = ButtonState::Hover;
    hasBeenPressed = false;
}

#include "Button.h"

Button::Button(sf::Vector2f position, sf::Vector2f dimensions, const std::string& text,
               const sf::Font& font, sf::Color baseColor, sf::Color hoverColor,
               sf::Color activeColor)
    : UiComponent() {
    this->shape.setPosition(position);
    this->shape.setSize(dimensions);

    this->text.setFont(font);
    this->text.setString(text);
    this->text.setFillColor(sf::Color::White);
    this->text.setCharacterSize(14);

    this->baseColor = baseColor;
    this->hoverColor = hoverColor;
    this->activeColor = activeColor;

    this->shape.setFillColor(this->baseColor);

    // Center text according to shape size
    this->text.setOrigin(
        this->text.getGlobalBounds().width / 2.f + this->text.getLocalBounds().left,
        this->text.getGlobalBounds().height / 2.f + this->text.getLocalBounds().top);
    this->text.setPosition(
        this->shape.getPosition().x + (this->shape.getGlobalBounds().width / 2.f),
        this->shape.getPosition().y + (this->shape.getGlobalBounds().height / 2.f));
}

Button::~Button() {}

void Button::update([[maybe_unused]] const sf::Vector2f mousePosView, [[maybe_unused]] const sf::Vector2i mousePosWindow) {
    shape.getGlobalBounds();
    if (this->shape.getGlobalBounds().contains(sf::Vector2f(mousePosWindow))) {
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
            this->state = ButtonState::Active;
            this->shape.setFillColor(this->activeColor);
        } else {
            this->state = ButtonState::Hover;
            this->shape.setFillColor(this->hoverColor);
        }
    } else {
        this->state = ButtonState::Default;
        this->shape.setFillColor(this->baseColor);
    }
}

void Button::render(sf::RenderTarget& target) {
    target.draw(this->shape);
    target.draw(this->text);
}

bool Button::isActive() {
    return this->state == ButtonState::Active;
}

void Button::resetState() {
    this->state = ButtonState::Default;
}

#include "DialogBox.h"

DialogBox::DialogBox(const std::string& text, sf::Vector2f size, sf::Vector2f position,
                     const sf::Font& font)
    : background(size) {
    this->background.setPosition(position);
    this->background.setFillColor(sf::Color::White);
    this->background.setOutlineColor(sf::Color::Black);
    this->background.setOutlineThickness(5);

    this->text.setFont(font);
    this->text.setString(text);
    this->text.setCharacterSize(24);
    this->text.setFillColor(sf::Color::White);
    this->text.setOutlineColor(sf::Color::Black);
    this->text.setOutlineThickness(5);
    this->text.setPosition({ position.x + this->background.getGlobalBounds().width / 10.f,
                             position.y + this->background.getGlobalBounds().height / 5.f });
}
DialogBox::~DialogBox() {}

void DialogBox::render(sf::RenderTarget& target) {
    target.draw(this->background);
    target.draw(this->text);
}
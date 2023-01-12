#include "DialogBox.h"

DialogBox::DialogBox(sf::Vector2f size, sf::Vector2f position, const sf::Font& font,
                     const std::string& text)
    : background_(size) {
    background_.setPosition(position);
    background_.setFillColor(sf::Color::White);
    background_.setOutlineColor(sf::Color::Black);
    background_.setOutlineThickness(5);

    text_.setFont(font);
    text_.setString(text);
    text_.setCharacterSize(24);
    text_.setFillColor(sf::Color::White);
    text_.setOutlineColor(sf::Color::Black);
    text_.setOutlineThickness(5);
    text_.setPosition({ position.x + background_.getGlobalBounds().width / 10.f,
                        position.y + background_.getGlobalBounds().height / 5.f });
}
DialogBox::~DialogBox() {}

void DialogBox::update([[maybe_unused]] sf::Vector2f mousePosView,
                       [[maybe_unused]] sf::Vector2i mousePosWindow){};

void DialogBox::render(sf::RenderTarget& target) {
    target.draw(background_);
    target.draw(text_);
}

bool DialogBox::isActive() {
    return false;
};

void DialogBox::resetState(){};

void DialogBox::setMessage(const std::string& msg) {
    text_.setString(msg);
};
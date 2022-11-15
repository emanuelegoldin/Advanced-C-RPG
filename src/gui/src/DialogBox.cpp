#include "DialogBox.h"

DialogBox::DialogBox(std::string text, sf::Vector2f size, sf::Vector2f position, const Font& font)
    :   background(size),
        font(font)
    {
        this->background.setPosition(position);
        this->background.setFillColor(sf::Color::White);
        this->background.setOutlineColor(sf::Color::Black);
        this->background.setOutlineThickness(5);

        this->text.setFont(this->font.font());
        this->text.setString(text);
        this->text.setCharacterSize(24);
        this->text.setFillColor(sf::Color::White);
        this->text.setOutlineColor(sf::Color::Black);
        this->text.setOutlineThickness(5);
        this->text.setPosition({
            position.x + this->background.getGlobalBounds().width / 10.f,
            position.y + this->background.getGlobalBounds().height / 2.f
        });
    }
DialogBox::~DialogBox(){}

void DialogBox::render(sf::RenderTarget& target){
    target.draw(this->background);
    target.draw(this->text);
}
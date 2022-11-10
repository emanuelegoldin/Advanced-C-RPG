#include "Button.h"

Button::Button(sf::Vector2f position, sf::Vector2f dimensions, const std::string& text, const Font& font, sf::Color baseColor, sf::Color hoverColor, sf::Color activeColor)
    : UiComponent()
{
	this->shape.setPosition(position);
	this->shape.setSize(dimensions);

	this->text.setFont(font.font());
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
		this->text.getGlobalBounds().height / 2.f + this->text.getLocalBounds().top
	);
	this->text.setPosition(
		this->shape.getPosition().x + (this->shape.getGlobalBounds().width / 2.f),
		this->shape.getPosition().y + (this->shape.getGlobalBounds().height / 2.f)
	);
}

Button::~Button()
{
}

void Button::update(const sf::Vector2f mousePosView)
{
	if (this->shape.getGlobalBounds().contains(mousePosView))
	{
		if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
		{
			this->state = ACTIVE;
		} else {
            this->state = HOVER;
        }
	} else {
        this->state = DEFAULT;
    }
    switch (this->state) {
        case DEFAULT:
            this->shape.setFillColor(this->baseColor);
            break;
        case HOVER:
            this->shape.setFillColor(this->hoverColor);
            break;
        case ACTIVE:
            this->shape.setFillColor(this->activeColor);
            break;
    }
}

void Button::render(sf::RenderTarget& target)
{
	target.draw(this->shape);
	target.draw(this->text);
}

bool Button::isPressed()
{
	return this->state == ACTIVE;
}

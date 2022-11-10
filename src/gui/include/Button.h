#ifndef BUTTON_H
#define BUTTON_H

#include <iostream>
#include <cstdlib>

// SFML includes
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

#include "Font.h"
#include "UiComponent.h"

class Button :
    public UiComponent
{
private:
	sf::RectangleShape shape;
	sf::Text text;
	sf::Color baseColor;
	sf::Color hoverColor;
	sf::Color activeColor;

public:
	Button(sf::Vector2f position, sf::Vector2f dimensions, std::string text, const Font& font, sf::Color baseColor, sf::Color hoverColor, sf::Color activeColor);
	~Button();

	void update(sf::Vector2f mousePosView);
	void render(sf::RenderTarget& target);
	virtual void pressed();
};

#endif

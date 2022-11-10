#ifndef UI_COMPONENT_H
#define UI_COMPONENT_H

#include <iostream>
#include <cstdlib>

// SFML includes
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

#include "Font.h"

class UiComponent
{
private:

public:
	UiComponent();
	~UiComponent();

	virtual void update(sf::Vector2f mousePosView) = 0;
	virtual void render(sf::RenderTarget& target) = 0;
};

#endif

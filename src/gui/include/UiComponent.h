#ifndef UI_COMPONENT_H
#define UI_COMPONENT_H

#include <cstdlib>
#include <iostream>


// SFML includes
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>


#include "Font.h"

class UiComponent {
  private:
    std::map<std::string, std::unique_ptr<UiComponent>> children;

  public:
    UiComponent();
    virtual ~UiComponent();

    virtual void update(sf::Vector2f mousePosView) = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual bool isActive() = 0;

    virtual void renderSelfAndChildren(sf::RenderTarget& target);
    virtual std::unique_ptr<UiComponent> findChildById(const std::string& id);
};

#endif

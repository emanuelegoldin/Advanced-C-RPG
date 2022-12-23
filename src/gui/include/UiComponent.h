#ifndef UI_COMPONENT_H
#define UI_COMPONENT_H

#include <cstdlib>
#include <iostream>
#include <memory>

// SFML includes
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

class UiComponent {
  protected:
    std::map<std::string, std::unique_ptr<UiComponent>> children;

  public:
    UiComponent();
    virtual ~UiComponent();

    virtual void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual bool isActive() = 0;

    virtual void renderSelfAndChildren(sf::RenderTarget& target);
    virtual std::unique_ptr<UiComponent> findChildById(const std::string& id);

    virtual void scaleByVector(sf::Vector2f scaleVector, sf::Vector2f newPosition);
};

#endif

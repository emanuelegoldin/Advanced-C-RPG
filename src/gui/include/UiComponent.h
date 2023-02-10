#pragma once

#include <cstdlib>
#include <iostream>
#include <memory>

// SFML includes
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

#include "Item.h"

class UiComponent {
  private:
  protected:
    struct compStringsWithLength {
        bool operator()(const std::string& a, const std::string& b) const {
            if (a.length() == b.length()) {
                return a < b;
            }
            return a.length() < b.length();
        }
    };
    std::map<std::string, std::unique_ptr<UiComponent>, compStringsWithLength> children;

  public:
    UiComponent();
    UiComponent(UiComponent&& other) noexcept = default;
    virtual ~UiComponent();

    virtual void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual bool isActive() const = 0;
    virtual void resetState() = 0;

    virtual void renderSelfAndChildren(sf::RenderTarget& target);
    virtual std::unique_ptr<UiComponent> findChildById(const std::string& id);
    virtual void scaleByVector(sf::Vector2f scaleVector, sf::Vector2f newPosition);
    virtual uint32_t getContainedItemId();
    virtual void updateContainedItem(uint32_t itemId, const sf::Sprite& sprite, uint32_t quantity);
    virtual void handleEvent(const sf::Event& event);
};

#pragma once

#include "UiComponent.h"
#include <string>

#include <SFML/Graphics.hpp>

class DialogBox : public UiComponent {
  private:
    sf::Text text_;
    sf::RectangleShape background_;

  public:
    DialogBox(sf::Vector2f size, sf::Vector2f position, const sf::Font& font,
              const std::string& text = { "" });
    ~DialogBox();

    void setMessage(const std::string& msg);

    virtual void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    virtual void render(sf::RenderTarget& target) override;
    virtual bool isActive() override;
    virtual void resetState() override;
};
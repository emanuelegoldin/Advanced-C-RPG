#ifndef BUTTON_H
#define BUTTON_H

#include "UiComponent.h"

class Button : public UiComponent {
  private:
    enum class ButtonState { Default, Hover, Active };
    ButtonState state = ButtonState::Default;
    sf::RectangleShape shape;
    sf::Text text;
    sf::Color baseColor;
    sf::Color hoverColor;
    sf::Color activeColor;

  public:
    Button(sf::Vector2f position, sf::Vector2f dimensions, const std::string& text,
           const sf::Font& font, sf::Color baseColor, sf::Color hoverColor, sf::Color activeColor);
    virtual ~Button();

    void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() override;
    void resetState() override;
};

#endif

#pragma once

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
    const sf::Texture& baseTexture;
    const sf::Texture& hoverTexture;
    const sf::Texture& activeTexture;
    bool hasBeenPressed = false;

  public:
    Button(sf::Vector2f position, sf::Vector2f dimensions, const std::string& text,
           const sf::Font& font, sf::Color baseColor, sf::Color hoverColor, sf::Color activeColor,
           const sf::Texture& baseTexture, const sf::Texture& hoverTexture,
           const sf::Texture& activeTexture);
    Button(const Button& other) = default;
    Button(Button&& other) noexcept = default;
    virtual ~Button();

    void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() const override;
    void resetState() override;
    void handleEvent(const sf::Event& event) override;

    /**
     * @brief Reset the button state such that another click can be performed right away.
     *        Note that this method is only valid IFF the cursor still resides on the button.
     */
    void resetAfterPress();
};
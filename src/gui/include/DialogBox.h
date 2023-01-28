#pragma once

#include "UiComponent.h"
#include <string>

#include <SFML/Graphics.hpp>

class DialogBox : public UiComponent {
  private:
    static const inline sf::Vector2f text_indent{ 0.05f, 0.1f };

  private:
    sf::RectangleShape background_;
    sf::Text text_;
    bool show_on_screen_ = false;
    sf::Vector2f scale_size_;
    sf::Vector2f scale_padding_;
    sf::Vector2f scale_position_;
    float outline_thickness_;
    uint character_size_;
    float letter_spacing_;
    float line_spacing_;

    void setSize(const sf::Vector2f& size);
    void setRelativePosition(const sf::Vector2f& renderWindowSize);

  public:
    DialogBox(const sf::Vector2f& windowSize, const sf::Font& font,
              const config::Config& initialValues);
    DialogBox(DialogBox&& other) = default;
    ~DialogBox();

    void setMessage(const std::string& msg);
    void setShow();
    void setFont(const sf::Font& font);
    void moveText(const sf::Vector2f& move);
    void setTexture(const sf::Texture& texture);
    float getWidth() const;
    float getHeight() const;
    void setPosition(const sf::Vector2f& position);
    void scaleToText();

    virtual void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    virtual void render(sf::RenderTarget& target) override;
    virtual bool isActive() const override;
    virtual void resetState() override;
    virtual void handleEvent(const sf::Event& event) override;
    /* virtual void scaleByVector(sf::Vector2f scaleVector, sf::Vector2f newPosition) override; */
};
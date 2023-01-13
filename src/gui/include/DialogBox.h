#pragma once

#include "UiComponent.h"
#include <string>

#include <SFML/Graphics.hpp>

class DialogBox : public UiComponent {
  private:
    sf::RectangleShape background_;
    sf::Text text_;
    bool show_on_screen_ = false;

    void setPosition(const sf::Vector2f& position);

  public:
    DialogBox();
    DialogBox(sf::Vector2f size, sf::Vector2f position, const sf::Font& font,
              const std::string& text = { "" });
    ~DialogBox();

    void setMessage(const std::string& msg);
    void setShow();
    void setFont(const sf::Font& font);
    void setSize(const sf::Vector2f& size);

    virtual void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    virtual void render(sf::RenderTarget& target) override;
    virtual bool isActive() override;
    virtual void resetState() override;
    virtual void handleEvent(const sf::Event& event) override;
};
#pragma once

#include "UiComponent.h"

class InteractDialog : public UiComponent {
private:
    enum class InteractDialogState { Shown, Hidden };
    InteractDialogState state = InteractDialogState::Hidden;
    const sf::Vector2f& window_size;
    const sf::Font& font;
    const sf::Texture& keyboard_button_texture;
    const std::string default_description;
    sf::Text description;
    sf::RectangleShape keyboard_button;
    sf::Vector2f margin;

public:
    InteractDialog(const sf::Vector2f& windowSize, const config::Config& initialValues,
                   const ResourceLoader& loader);
    ~InteractDialog() override;

    void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() const override;
    void resetState() override;

    void setDescription(const std::string& newDescription);
    void alignAtBottomRight();
    void show();
};

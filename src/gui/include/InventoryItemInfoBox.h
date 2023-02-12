#pragma once

#include "Button.h"
#include "UiComponent.h"


class InventoryItemInfoBox : public UiComponent {
  private:
    enum class InventoryItemInfoBoxState { Shown, Hidden };
    InventoryItemInfoBoxState state = InventoryItemInfoBoxState::Hidden;
    uint32_t itemId;
    sf::Sprite itemSprite;
    sf::Text itemDescriptionTextElem;
    sf::Text itemEffectDescriptionTextElem;
    sf::RectangleShape itemInfoGrid;
    const sf::Font& font;
    sf::Vector2f itemScaleVector;

    const sf::Vector2f item_sprite_position;
    const sf::Vector2f item_sprite_size;
    const sf::Vector2f item_description_position;
    const int font_size;
    const float font_outline_thickness;
    const float font_letter_spacing;

  public:
    InventoryItemInfoBox(sf::Vector2f position, const config::Config& initialValues,
                         const ResourceLoader& loader, const sf::Font& font);

    void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() const override;
    void resetState() override;
    void scaleByVector(sf::Vector2f scaleVector, sf::Vector2f newPosition) override;
    uint32_t getContainedItemId() override;

    void showItemInfo(uint32_t itemId, const sf::Sprite& sprite, sf::Vector2f itemScaleVector,
                      const std::string& description, const std::string& effectDescription);
};

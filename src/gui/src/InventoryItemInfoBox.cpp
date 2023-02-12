#include "InventoryItemInfoBox.h"

InventoryItemInfoBox::InventoryItemInfoBox(sf::Vector2f position,
                                           const config::Config& initialValues,
                                           const ResourceLoader& loader, const sf::Font& font)
                : UiComponent(),
                itemId(0),
                font(font),
                item_sprite_position(
                        initialValues.value<sf::Vector2f>({ "item_info_box", "configuration", "item_sprite_position" })
                        ),
                item_sprite_size(
                        initialValues.value<sf::Vector2f>({ "item_info_box", "configuration", "item_sprite_size" })
                        ),
                item_description_position(
                        initialValues.value<sf::Vector2f>({ "item_info_box", "configuration", "item_description_position" })
                        ),
                font_size(
                        initialValues.value<int>({ "item_info_box", "configuration", "font_size" })
                        ),
                font_outline_thickness(
                      initialValues.value<float>({ "item_info_box", "configuration", "font_outline_thickness" })
                      ),
                font_letter_spacing(
                      initialValues.value<float>({ "item_info_box", "configuration", "font_letter_spacing" })
                ) {
    itemInfoGrid.setPosition(position);
    itemInfoGrid.setTexture(
        &loader.getTexture(initialValues.value<std::string>({ "item_info_texture" })));
    itemInfoGrid.setSize(sf::Vector2f(itemInfoGrid.getTexture()->getSize()));
    itemDescriptionTextElem.setFont(font);
    itemDescriptionTextElem.setCharacterSize(font_size);
    itemDescriptionTextElem.setOutlineThickness(font_outline_thickness);
    itemDescriptionTextElem.setOutlineColor(sf::Color::Black);
    itemDescriptionTextElem.setLetterSpacing(font_letter_spacing);

    itemEffectDescriptionTextElem.setFont(font);
    itemEffectDescriptionTextElem.setCharacterSize(font_size);
    itemEffectDescriptionTextElem.setOutlineThickness(font_outline_thickness);
    itemEffectDescriptionTextElem.setFillColor(sf::Color::Green);
    itemEffectDescriptionTextElem.setOutlineColor(sf::Color::Black);
    itemEffectDescriptionTextElem.setLetterSpacing(font_letter_spacing);
}

void InventoryItemInfoBox::update([[maybe_unused]] sf::Vector2f mousePosView,
                                  [[maybe_unused]] sf::Vector2i mousePosWindow) {
    if (state == InventoryItemInfoBoxState::Hidden) {
        return;
    }
    for (auto& ui_component : children) {
        ui_component.second->update(mousePosView, mousePosWindow);
    }
}
void InventoryItemInfoBox::render(sf::RenderTarget& target) {
    state = InventoryItemInfoBoxState::Shown;
    target.draw(itemInfoGrid);
    target.draw(itemDescriptionTextElem);
    target.draw(itemEffectDescriptionTextElem);
    target.draw(itemSprite);
}
bool InventoryItemInfoBox::isActive() const {
    return state == InventoryItemInfoBoxState::Shown;
}
void InventoryItemInfoBox::resetState() {
    state = InventoryItemInfoBoxState::Hidden;
}

void InventoryItemInfoBox::scaleByVector(sf::Vector2f scaleVector, sf::Vector2f newPosition) {
    itemInfoGrid.setPosition(newPosition);
    itemInfoGrid.setScale(scaleVector);
    itemSprite.setScale(itemScaleVector.x * scaleVector.x, itemScaleVector.y * scaleVector.y);
    itemSprite.setPosition(
        { itemInfoGrid.getGlobalBounds().left + item_sprite_position.x * scaleVector.x,
          itemInfoGrid.getGlobalBounds().top + item_sprite_position.y * scaleVector.y });
    itemDescriptionTextElem.setPosition(
        { itemInfoGrid.getGlobalBounds().left + item_description_position.x * scaleVector.x,
          itemInfoGrid.getGlobalBounds().top + item_description_position.y * scaleVector.y });
    itemEffectDescriptionTextElem.setPosition(
        { itemDescriptionTextElem.getPosition().x,
          itemDescriptionTextElem.getPosition().y +
              itemDescriptionTextElem.getGlobalBounds().height + 4 * scaleVector.y });
}

void InventoryItemInfoBox::showItemInfo(const uint32_t id, const sf::Sprite& sprite,
                                        sf::Vector2f originalItemSize,
                                        const std::string& description,
                                        const std::string& effectDescription) {
    state = InventoryItemInfoBoxState::Shown;
    itemId = id;
    itemSprite = sprite;
    itemScaleVector = { item_sprite_size.x / originalItemSize.x,
                        item_sprite_size.y / originalItemSize.y };
    itemDescriptionTextElem.setString(description);
    itemEffectDescriptionTextElem.setString(effectDescription);
}

uint32_t InventoryItemInfoBox::getContainedItemId() {
    return itemId;
}

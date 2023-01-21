#include "ItemCell.h"

ItemCell::ItemCell(sf::Vector2f position, sf::Vector2f dimensions, const uint32_t itemId,
                   const uint32_t itemCount, const sf::Texture& itemSelectTexture,
                   const sf::Font& font)

    : UiComponent(), itemId(itemId), itemSelectTexture(itemSelectTexture) {
    shape.setPosition(position);
    shape.setSize(dimensions);
    shape.setOutlineThickness(2);
    shape.setOutlineColor(sf::Color::Transparent);

    itemCountText.setString(std::to_string(itemCount));
    itemCountText.setFont(font);
    itemCountText.setFillColor(sf::Color::White);
    itemCountText.setCharacterSize(fontSize);
    itemCountText.setOutlineColor(sf::Color::Black);
    itemCountText.setOutlineThickness(fontOutlineThickness);
}

ItemCell::~ItemCell() = default;

void ItemCell::update([[maybe_unused]] sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) {
    if (hasBeenPressed) {
        return;
    }
    if (shape.getGlobalBounds().contains(sf::Vector2f(mousePosWindow))) {
        state = ItemCellState::Hover;
        shape.setTexture(nullptr);
        shape.setFillColor(hoverColor);
        shape.setOutlineColor(hoverColor);
        shape.setOutlineThickness(2);
    } else {
        resetState();
    }
}

void ItemCell::render(sf::RenderTarget& target) {
    target.draw(shape);
    target.draw(itemSprite);
    if (itemQuantity > 1) {
        target.draw(itemCountText);
    }
}

bool ItemCell::isActive() const {
    return this->state == ItemCellState::Active;
}

void ItemCell::resetState() {
    state = ItemCellState::Default;
    hasBeenPressed = false;
    shape.setOutlineColor(sf::Color::Transparent);
    shape.setFillColor(sf::Color::Transparent);
}

void ItemCell::scaleByVector(sf::Vector2f scaleVector, sf::Vector2f newPosition) {
    shape.setPosition(newPosition);
    shape.setScale(scaleVector);
    itemSprite.setScale(scaleVector);
    itemSprite.setPosition(shape.getPosition());
    itemCountText.setPosition(shape.getGlobalBounds().left + shape.getGlobalBounds().width -
                                  itemCountText.getLocalBounds().width,
                              shape.getGlobalBounds().top + shape.getGlobalBounds().height -
                                  itemCountText.getLocalBounds().height);
    if (scaleVector.x >= 1) {
        itemCountText.setCharacterSize(fontSize * static_cast<unsigned int>(scaleVector.x));
    }
    itemCountText.setOutlineThickness(fontOutlineThickness * scaleVector.x);
}

uint32_t ItemCell::getContainedItemId() {
    return itemId;
}

void ItemCell::handleEvent(const sf::Event& event) {
    if (state == ItemCellState::Hover) {
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            hasBeenPressed = true;
            shape.setOutlineColor(activeColor);
            shape.setOutlineThickness(2);
            shape.setTexture(&itemSelectTexture);
            shape.setOutlineColor(sf::Color(0, 0, 0, 0));
            shape.setFillColor(sf::Color::White);
            state = ItemCellState::Active;
        } else if (event.type == sf::Event::MouseButtonReleased &&
                   event.mouseButton.button == sf::Mouse::Left && hasBeenPressed) {
            state = ItemCellState::Active;
        }
    }
}

void ItemCell::updateContainedItem(const uint32_t id, const sf::Sprite& sprite, uint32_t quantity) {
    itemId = id;
    itemSprite = sprite;
    itemQuantity = quantity;
    itemCountText.setString(std::to_string(itemQuantity));
}

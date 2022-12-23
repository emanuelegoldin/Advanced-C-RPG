#include "ItemCell.h"

#include <utility>

ItemCell::ItemCell(sf::Vector2f position, sf::Vector2f dimensions, sf::Sprite  itemSprite, const uint32_t itemCount,
                   const sf::Font& font) : UiComponent(), itemSprite(std::move(itemSprite)) {
    shape.setPosition(position);
    shape.setSize(dimensions);
    shape.setFillColor(sf::Color::Transparent);

    itemCountText.setString(std::to_string(itemCount));
    itemCountText.setFont(font);
    itemCountText.setFillColor(sf::Color::White);
    itemCountText.setCharacterSize(25);
    itemCountText.setOutlineColor(sf::Color::Black);
    itemCountText.setOutlineThickness(2);
}

ItemCell::~ItemCell() = default;

void ItemCell::update([[maybe_unused]] sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) {
    shape.getGlobalBounds();
    if (shape.getGlobalBounds().contains(sf::Vector2f(mousePosWindow))) {
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
            state = ItemCellState::Active;
            shape.setOutlineColor(activeColor);
            shape.setOutlineThickness(2);
        } else {
            state = ItemCellState::Hover;
            shape.setOutlineColor(hoverColor);
            shape.setOutlineThickness(2);
        }
    } else {
        state = ItemCellState::Default;
        shape.setOutlineColor(sf::Color::Transparent);
        shape.setOutlineThickness(0);
    }
}

void ItemCell::render(sf::RenderTarget &target) {
    target.draw(shape);
    target.draw(itemSprite);
    target.draw(itemCountText);
}

bool ItemCell::isActive() {
    return false;
}

void ItemCell::scaleByVector(sf::Vector2f scaleVector, sf::Vector2f newPosition) {
    shape.setPosition(newPosition);
    shape.setScale(scaleVector);
    shape.setPosition(shape.getPosition());
    itemSprite.setScale(scaleVector);
    itemSprite.setPosition(shape.getPosition());
    itemCountText.setPosition(this->shape.getGlobalBounds().left + this->shape.getGlobalBounds().width - itemCountText.getLocalBounds().width, this->shape.getGlobalBounds().top + this->shape.getGlobalBounds().height - itemCountText.getLocalBounds().height);
}

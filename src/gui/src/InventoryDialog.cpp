
#include "InventoryDialog.h"

InventoryDialog::InventoryDialog(sf::Vector2f position, sf::Vector2f dimensions, const sf::Font& font, ItemLoader& itemLoader) : sword(itemLoader.loadItemFromId(1)), hammer(itemLoader.loadItemFromId(2)), axe(itemLoader.loadItemFromId(3)) {
    auto baseBtnColor = sf::Color(70, 70, 70, 200);
    auto hoverBtnColor = sf::Color(150, 150, 150, 255);
    auto activeBtnColor = sf::Color(20, 20, 20, 200);
    mainFrame.setPosition(position);
    mainFrame.setSize(dimensions);
    mainFrame.setFillColor(sf::Color(10, 10, 10, 100));
    children["INVENTORY_GRID"] = std::make_unique<Button>(sf::Vector2f(50.f, 50.f), sf::Vector2f(150.f, 50.f), "Item",
                                                                font, baseBtnColor, hoverBtnColor, activeBtnColor);
    sword = itemLoader.loadItemFromId(1);
    hammer = itemLoader.loadItemFromId(2);

    sword.sprite.setPosition(10, 10);
    hammer.sprite.setPosition(80, 10);
    axe.sprite.setPosition(150, 10);
}

InventoryDialog::~InventoryDialog() = default;

void InventoryDialog::update(const sf::Vector2f mousePosView, const sf::Vector2i mousePosWindow) {
    for (auto& ui_component : children) {
        ui_component.second->update(mousePosView, mousePosWindow);
    }
}

void InventoryDialog::render(sf::RenderTarget &target) {
    target.draw(mainFrame);
    target.draw(sword.sprite);
    target.draw(hammer.sprite);
    target.draw(axe.sprite);
}

bool InventoryDialog::isActive() {
    return false;
}

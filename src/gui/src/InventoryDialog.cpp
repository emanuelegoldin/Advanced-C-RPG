
#include "InventoryDialog.h"

InventoryDialog::InventoryDialog(sf::Vector2f position, sf::Vector2f dimensions, ItemLoader& itemLoader, Player& player, const config::Config& initialValues, const ResourceLoader& loader)
        : player(player), itemLoader(itemLoader), font(loader.getFont(initialValues.value<std::string>({ "font" }))) {
    mainFrame.setPosition(position);
    mainFrame.setSize(dimensions);
    mainFrame.setFillColor(sf::Color(10, 10, 10, 100));
    inventoryGrid.setTexture(
            &loader.getTexture(initialValues.value<std::string>({ "texture" }))
            );
    inventoryGrid.setPosition({50, 50});
    inventoryGrid.setSize(sf::Vector2f(inventoryGrid.getTexture()->getSize()));

    int cell_num = 1;
    sf::Vector2f itemPos = sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) + firstItemPosition;
    for(auto& item : player.getInventory().getAllItems()) {
        auto &loadedItem = itemLoader.loadItemFromId(item.first);
        children["INVENTORY_CELL_" + std::to_string(cell_num)] = std::make_unique<ItemCell>(itemPos, sf::Vector2f(
                32, 32), std::move(loadedItem.sprite), item.second, font);
        cell_num++;
        if (cell_num > numOfCols) {
            itemPos.x = firstItemPosition.x;
            itemPos.y = firstItemPosition.y + 36 + spacingBetweenCells.y;
        }
        else {
            itemPos.x += (32 + spacingBetweenCells.x);
        }
    }
}

InventoryDialog::~InventoryDialog() = default;

void InventoryDialog::update(const sf::Vector2f mousePosView, const sf::Vector2i mousePosWindow) {
    for (auto& ui_component : children) {
        ui_component.second->update(mousePosView, mousePosWindow);
    }
}

void InventoryDialog::render(sf::RenderTarget &target) {

    auto scaleVector = getScaleVector(target);
    target.draw(mainFrame);
    target.draw(inventoryGrid);

    inventoryGrid.setScale(scaleVector);
    scaleChildren(scaleVector);
}

void InventoryDialog::scaleChildren(sf::Vector2f scaleVector){
    if(!isScaled) {
        int cell_num = 1;
        sf::Vector2f itemPos = sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) + firstItemPosition * scaleVector.x;
        for (auto &child: children) {
//        auto& loadedItem = itemLoader.loadItemFromId(item.first);
////        loadedItem.sprite.setPosition(itemPos);
////        loadedItem.sprite.setScale(getScaleVector(target));
////        target.draw(loadedItem.sprite);
////        sf::Text itemCount = sf::Text(std::to_string(item.second), font);
////        itemCount.setPosition(loadedItem.sprite.getGlobalBounds().left + loadedItem.sprite.getGlobalBounds().width - itemCount.getLocalBounds().width, loadedItem.sprite.getGlobalBounds().top + loadedItem.sprite.getGlobalBounds().height - itemCount.getLocalBounds().height);
////        itemCount.setFillColor(sf::Color::White);
////        itemCount.setCharacterSize(25);
////        itemCount.setOutlineColor(sf::Color::Black);
////        itemCount.setOutlineThickness(2);
////        target.draw(itemCount);
//        children["INVENTORY_CELL_" + std::to_string(cell_num)] = std::make_unique<ItemCell>(itemPos, sf::Vector2f(32 * scaleVector.x, 32 * scaleVector.y), loadedItem.sprite, item.second, font);
//        cell_num++;
//        itemPos.x += 38 * scaleVector.x;
//        loadedItem.sprite.setScale(scaleVector);
            child.second->scaleByVector(scaleVector, itemPos);
            cell_num++;
            if (cell_num > numOfCols) {
                itemPos.x = firstItemPosition.x * scaleVector.x;
                itemPos.y = (itemPos.y + 32 + spacingBetweenCells.y) * scaleVector.y;
            }
            else {
                itemPos.x += (32 + spacingBetweenCells.x) * scaleVector.x;
            }
        }
        isScaled = true;
    }
}

bool InventoryDialog::isActive() {
    return false;
}

sf::Vector2f InventoryDialog::getScaleVector(sf::RenderTarget &target) {
    float factor = (static_cast<float>(target.getView().getSize().x - 100)) / inventoryGrid.getSize().x;
    return { factor, factor };
}

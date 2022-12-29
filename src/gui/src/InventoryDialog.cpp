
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
        children["INVENTORY_CELL_" + std::to_string(cell_num++)] = std::make_unique<ItemCell>(itemPos, sf::Vector2f(
                static_cast<float>(cellWidth), static_cast<float>(cellHeight)), std::move(loadedItem.sprite), item.second, font);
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
    if (!isScaled) {
        scaleChildren(scaleVector);
        isScaled = true;
    }
}

void InventoryDialog::scaleChildren(sf::Vector2f scaleVector){
    int cell_num = 1;
    int row_num = 1;
    sf::Vector2f itemPos = sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) + firstItemPosition * scaleVector.x;
    for (auto &child: children) {
        child.second->scaleByVector(scaleVector, itemPos);
        cell_num++;
        if (cell_num > numOfCols) {
            itemPos.x = inventoryGrid.getGlobalBounds().left + firstItemPosition.x * scaleVector.x;
            itemPos.y = inventoryGrid.getGlobalBounds().top + (firstItemPosition.y + (static_cast<float>(cellHeight) + spacingBetweenCells.y) * static_cast<float>(row_num)) * scaleVector.y;
            row_num++;
            cell_num = 1;
        }
        else {
            itemPos.x += (static_cast<float>(cellWidth) + spacingBetweenCells.x) * scaleVector.x;
        }
    }
}

bool InventoryDialog::isActive() {
    return false;
}

sf::Vector2f InventoryDialog::getScaleVector(sf::RenderTarget &target) {
    float factor = (static_cast<float>(target.getView().getSize().x - 100)) / inventoryGrid.getSize().x;
    return { factor, factor };
}

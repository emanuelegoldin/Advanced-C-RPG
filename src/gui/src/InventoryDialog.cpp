
#include "InventoryDialog.h"

InventoryDialog::InventoryDialog(sf::Vector2f position, sf::Vector2f dimensions,
                                 const ItemLoader& itemLoader, Player& player,
                                 const config::Config& initialValues, const ResourceLoader& loader)
    : playerSprite(player.getSprite()), player(player), itemLoader(itemLoader),
      font(loader.getFont(initialValues.value<std::string>({ "font" }))) {
    mainFrame.setPosition(position);
    mainFrame.setSize(dimensions);
    mainFrame.setFillColor(sf::Color(10, 10, 10, 100));
    inventoryGrid.setTexture(&loader.getTexture(initialValues.value<std::string>({ "texture" })));
    inventoryGrid.setPosition({ 50, 50 });
    inventoryGrid.setSize(sf::Vector2f(inventoryGrid.getTexture()->getSize()));

    playerRect.setPosition(
        sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) +
        playerCharPosition + playerCharPadding);
    playerRect.setSize(playerCharSize - 2.f * playerCharPadding);
    playerRect.setTexture(playerSprite.getTexture());

    initItemCells();
    updateItemCells();
}

InventoryDialog::~InventoryDialog() = default;

void InventoryDialog::update(const sf::Vector2f mousePosView, const sf::Vector2i mousePosWindow) {
    // ignore updates if inventory is not shown
    if (state == InventoryDialogState::Hidden) {
        return;
    }
    for (auto& ui_component : children) {
        ui_component.second->update(mousePosView, mousePosWindow);
    }
}

void InventoryDialog::render(sf::RenderTarget& target) {
    state = InventoryDialogState::Shown;
    target.draw(mainFrame);
    target.draw(inventoryGrid);
    playerRect.setTextureRect(playerSprite.getTextureRect());
    target.draw(playerRect);

    auto scaleVector = getScaleVector(target);
    if (!isScaled) {
        scaleInventoryUi(scaleVector);
        isScaled = true;
    }
}

void InventoryDialog::initItemCells() {
    sf::Vector2f itemPos =
        sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) +
        firstItemPosition;
    for (int i = 1; i <= (numOfRows * numOfCols); i++) {
        children["INVENTORY_CELL_" + std::to_string(i)] = std::make_unique<ItemCell>(
            itemPos, sf::Vector2f(static_cast<float>(cellWidth), static_cast<float>(cellHeight)), 0,
            0, font);
    }
}

void InventoryDialog::updateItemCells() {
    int cell_num = 1;
    // fill cells with inventory items
    for (auto item : player.getInventory().getAllItems()) {
        auto& loadedItem = itemLoader.loadItemFromId(item.first);
        auto& itemCell = children["INVENTORY_CELL_" + std::to_string(cell_num++)];
        itemCell->updateContainedItem(loadedItem.getItemId(), loadedItem.sprite, item.second);
    }
    // reset empty cells
    for (int i = static_cast<int>(player.getInventory().getAllItems().size()) + 1;
         i < numOfCols * numOfRows; ++i) {
        auto& itemCell = children["INVENTORY_CELL_" + std::to_string(i)];
        itemCell->updateContainedItem(0, sf::Sprite(), 0);
    }
}

void InventoryDialog::scaleInventoryUi(sf::Vector2f scaleVector) {
    inventoryGrid.setScale(scaleVector);
    playerRect.setScale(scaleVector);
    playerRect.setPosition(
        sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) +
        (playerCharPosition + playerCharPadding) * scaleVector.x);
    scaleUiChildren(scaleVector);
}

void InventoryDialog::scaleUiChildren(const sf::Vector2f scaleVector) {
    int cell_num = 1;
    int row_num = 1;
    sf::Vector2f itemPos =
        sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) +
        firstItemPosition * scaleVector.x;
    for (auto& child : children) {
        child.second->scaleByVector(scaleVector, itemPos);
        cell_num++;
        if (cell_num > numOfCols) {
            itemPos.x = inventoryGrid.getGlobalBounds().left + firstItemPosition.x * scaleVector.x;
            itemPos.y =
                inventoryGrid.getGlobalBounds().top +
                (firstItemPosition.y + (static_cast<float>(cellHeight) + spacingBetweenCells.y) *
                                           static_cast<float>(row_num)) *
                    scaleVector.y;
            row_num++;
            cell_num = 1;
        } else {
            itemPos.x += (static_cast<float>(cellWidth) + spacingBetweenCells.x) * scaleVector.x;
        }
    }
}

bool InventoryDialog::isActive() const {
    return state == InventoryDialogState::Shown;
}

sf::Vector2f InventoryDialog::getScaleVector(const sf::RenderTarget& target) {
    float factorX =
        (static_cast<float>(target.getView().getSize().x - 100)) / inventoryGrid.getSize().x;
    return { factorX, factorX };
}

void InventoryDialog::handleEvent(const sf::Event& event) {
    // ignore events if inventory is not shown
    if (state == InventoryDialogState::Hidden) {
        return;
    }
    for (auto& child : children) {
        child.second->handleEvent(event);
        if (child.second->isActive()) {
            auto& playerInventory = player.getInventory();
            auto containedItemId = child.second->getContainedItemId();
            if (containedItemId != 0) {
                auto& item = itemLoader.loadItemFromId(child.second->getContainedItemId());
                if (playerInventory.canUseItem(item.getItemId())) {
                    item.useItem(player);
                    playerInventory.removeItemsFromInventory(item.getItemId(), 1);
                }
            }
            child.second->resetState();
        }
    }
    updateItemCells();
    isScaled = false;
}

void InventoryDialog::resetState() {
    state = InventoryDialogState::Hidden;
}

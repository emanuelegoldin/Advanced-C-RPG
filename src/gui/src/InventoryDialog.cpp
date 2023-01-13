
#include "InventoryDialog.h"

InventoryDialog::InventoryDialog(sf::Vector2f position, sf::Vector2f dimensions, const ItemLoader& itemLoader, Player& player, const config::Config& initialValues, const ResourceLoader& loader)
        : playerSprite(player.getSprite()), player(player), itemLoader(itemLoader), font(loader.getFont(initialValues.value<std::string>({"font" }))) {
    mainFrame.setPosition(position);
    mainFrame.setSize(dimensions);
    mainFrame.setFillColor(sf::Color(10, 10, 10, 100));
    inventoryGrid.setTexture(
            &loader.getTexture(initialValues.value<std::string>({ "texture" }))
            );
    inventoryGrid.setPosition({50, 50});
    inventoryGrid.setSize(sf::Vector2f(inventoryGrid.getTexture()->getSize()));

    playerRect.setPosition(sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) + playerCharPosition + playerCharPadding);
    playerRect.setSize(playerCharSize - 2.f * playerCharPadding);
    playerRect.setTexture(playerSprite.getTexture());

    initArmorCells();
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

void InventoryDialog::render(sf::RenderTarget &target) {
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

void InventoryDialog::initArmorCells() {
    sf::Vector2f cellPos = {0, 0};
    children[headArmorCellId] = std::make_unique<ItemCell>(cellPos, sf::Vector2f(
            static_cast<float>(cellWidth), static_cast<float>(cellHeight)), 0, 0, font);
    children[bodyArmorCellId] = std::make_unique<ItemCell>(cellPos, sf::Vector2f(
            static_cast<float>(cellWidth), static_cast<float>(cellHeight)), 0, 0, font);
    children[legArmorCellId] = std::make_unique<ItemCell>(cellPos, sf::Vector2f(
            static_cast<float>(cellWidth), static_cast<float>(cellHeight)), 0, 0, font);
    children[weaponCellId] = std::make_unique<ItemCell>(cellPos, sf::Vector2f(
            static_cast<float>(cellWidth), static_cast<float>(cellHeight)), 0, 0, font);
}

void InventoryDialog::initItemCells() {
    sf::Vector2f itemPos = sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) + firstItemPosition;
    for (int i = 1; i <= (numOfRows * numOfCols); i++) {
        children[inventoryCellIdPrefix + std::to_string(i)] = std::make_unique<ItemCell>(itemPos, sf::Vector2f(
                static_cast<float>(cellWidth), static_cast<float>(cellHeight)), 0, 0, font);
    }
}

void InventoryDialog::updateItemCells() {
    int cell_num = 1;
    // fill cells with inventory items
    for (auto item : player.getInventory().getAllItems()) {
        auto &loadedItem = itemLoader.loadItemFromId(item.first);
        auto &itemCell = children[inventoryCellIdPrefix + std::to_string(cell_num++)];
        itemCell->updateContainedItem(loadedItem.getItemId(), loadedItem.sprite, item.second);
    }
    // reset empty cells
    for (int i = static_cast<int>(player.getInventory().getAllItems().size()) + 1; i < numOfCols * numOfRows; ++i) {
        auto &itemCell = children[inventoryCellIdPrefix + std::to_string(i)];
        itemCell->updateContainedItem(0, sf::Sprite(), 0);
    }
}

void InventoryDialog::updateArmorCells() {
    auto &equippedItems = player.getInventory().getEquippedItems();
    if (equippedItems.find(EquipmentSlot::HeadArmorSlot) != equippedItems.end()) {
        auto &headArmorCell = children[headArmorCellId];
        if (equippedItems.at(EquipmentSlot::HeadArmorSlot) != 0) {
            auto &headArmorItem = itemLoader.loadItemFromId(equippedItems.at(EquipmentSlot::HeadArmorSlot));
            headArmorCell->updateContainedItem(headArmorItem.getItemId(), headArmorItem.sprite, 1);
        }
        else {
            headArmorCell->updateContainedItem(0, sf::Sprite(), 0);
        }
    }
    if (equippedItems.find(EquipmentSlot::BodyArmorSlot) != equippedItems.end()) {
        auto &bodyArmorCell = children[bodyArmorCellId];
        if (equippedItems.at(EquipmentSlot::BodyArmorSlot) != 0) {
            auto &bodyArmorItem = itemLoader.loadItemFromId(equippedItems.at(EquipmentSlot::BodyArmorSlot));
            bodyArmorCell->updateContainedItem(bodyArmorItem.getItemId(), bodyArmorItem.sprite, 1);
        }
        else {
            bodyArmorCell->updateContainedItem(0, sf::Sprite(), 0);
        }
    }
    if (equippedItems.find(EquipmentSlot::LegArmorSlot) != equippedItems.end()) {
        auto &legArmorCell = children[legArmorCellId];
        if (equippedItems.at(EquipmentSlot::LegArmorSlot) != 0) {
            auto &legArmorItem = itemLoader.loadItemFromId(equippedItems.at(EquipmentSlot::LegArmorSlot));
            legArmorCell->updateContainedItem(legArmorItem.getItemId(), legArmorItem.sprite, 1);
        }
        else {
            legArmorCell->updateContainedItem(0, sf::Sprite(), 0);
        }
    }
    if (equippedItems.find(EquipmentSlot::WeaponSlot) != equippedItems.end()) {
        auto &weaponCell = children[weaponCellId];
        if (equippedItems.at(EquipmentSlot::WeaponSlot) != 0) {
            auto &weaponItem = itemLoader.loadItemFromId(equippedItems.at(EquipmentSlot::WeaponSlot));
            weaponCell->updateContainedItem(weaponItem.getItemId(), weaponItem.sprite, 1);
        }
        else {
            weaponCell->updateContainedItem(0, sf::Sprite(), 0);
        }
    }
}

void InventoryDialog::scaleInventoryUi(sf::Vector2f scaleVector) {
    inventoryGrid.setScale(scaleVector);
    playerRect.setScale(scaleVector);
    playerRect.setPosition(
            sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) + (playerCharPosition + playerCharPadding) * scaleVector.x
    );
    scaleUiItemCells(scaleVector);
    scaleUiArmorCells(scaleVector);
}

void InventoryDialog::scaleUiItemCells(const sf::Vector2f scaleVector){
    int cell_num = 1;
    int row_num = 1;
    sf::Vector2f itemPos = sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) + firstItemPosition * scaleVector.x;
    for (auto &child : children) {
        if (!child.first.starts_with(inventoryCellIdPrefix)) continue;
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

void InventoryDialog::scaleUiArmorCells(const sf::Vector2f scaleVector){
    sf::Vector2f inventoryGridStartPos = sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left);
    children.at(headArmorCellId)->scaleByVector(scaleVector, inventoryGridStartPos + headArmorCellPosition * scaleVector.x);
    children.at(bodyArmorCellId)->scaleByVector(scaleVector, inventoryGridStartPos + bodyArmorCellPosition * scaleVector.x);
    children.at(legArmorCellId)->scaleByVector(scaleVector, inventoryGridStartPos + legArmorCellPosition * scaleVector.x);
    children.at(weaponCellId)->scaleByVector(scaleVector, inventoryGridStartPos + weaponCellPosition * scaleVector.x);
}

bool InventoryDialog::isActive() {
    return state == InventoryDialogState::Shown;
}

sf::Vector2f InventoryDialog::getScaleVector(const sf::RenderTarget &target) {
    float factorX = (static_cast<float>(target.getView().getSize().x - 100)) / inventoryGrid.getSize().x;
    return { factorX, factorX };
}

void InventoryDialog::handleEvent(const sf::Event& event) {
    // ignore events if inventory is not shown
    if (state == InventoryDialogState::Hidden) {
        return;
    }
    for (auto &child : children) {
        child.second->handleEvent(event);
        if (child.second->isActive()) {
            auto &playerInventory = player.getInventory();
            auto containedItemId = child.second->getContainedItemId();
            if (child.first.starts_with(inventoryCellIdPrefix)) {
                if (containedItemId != 0) {
                    auto &item = itemLoader.loadItemFromId(child.second->getContainedItemId());
                    if (playerInventory.canUseItem(item.getItemId())) {
                        item.useItem(player);
                    }
                }
            }
            else if (child.first.starts_with(equipmentCellIdPrefix)) {
                if (containedItemId != 0) {
                    playerInventory.unequipItem(containedItemId);
                }
            }
            child.second->resetState();
        }
    }
    updateItemCells();
    updateArmorCells();
    isScaled = false;
}

void InventoryDialog::resetState() {
    state = InventoryDialogState::Hidden;
}

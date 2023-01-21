
#include "InventoryDialog.h"

InventoryDialog::InventoryDialog(sf::Vector2f position, sf::Vector2f dimensions,
                                 const ItemLoader& itemLoader, Player& player,
                                 const config::Config& initialValues, const ResourceLoader& loader)
    : playerSprite(player.getSprite()), player(player), itemLoader(itemLoader),
      configValues(initialValues), loader(loader),
      itemSelectedTexture(
          loader.getTexture(configValues.value<std::string>({ "item_select_texture" }))),
      font(loader.getFont(initialValues.value<std::string>({ "font" }))) {
    mainFrame.setPosition(position);
    mainFrame.setSize(dimensions);
    mainFrame.setFillColor(sf::Color(10, 10, 10, 100));

    inventoryGrid.setTexture(&loader.getTexture(configValues.value<std::string>({ "texture" })));
    inventoryGrid.setPosition({ 50, 50 });
    inventoryGrid.setSize(sf::Vector2f(inventoryGrid.getTexture()->getSize()));

    playerRect.setPosition(

        sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) +

        player_char_position + player_char_padding);
    playerRect.setSize(player_char_size - 2.f * player_char_padding);
    playerRect.setTexture(playerSprite.getTexture());

    itemInfoBox =
        std::make_unique<InventoryItemInfoBox>(sf::Vector2f(0, 0), configValues, loader, font);

    initArmorCells();
    updateArmorCells();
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
    itemInfoBox->render(target);

    auto scaleVector = getScaleVector(target);
    if (!isScaled) {
        scaleInventoryUi(scaleVector);
        isScaled = true;
    }
}

void InventoryDialog::initArmorCells() {
    sf::Vector2f cellPos = { 0, 0 };
    children[head_armor_cell_id] = std::make_unique<ItemCell>(
        cellPos, sf::Vector2f(static_cast<float>(cell_width), static_cast<float>(cell_height)), 0,
        0, itemSelectedTexture, font);
    children[body_armor_cell_id] = std::make_unique<ItemCell>(
        cellPos, sf::Vector2f(static_cast<float>(cell_width), static_cast<float>(cell_height)), 0,
        0, itemSelectedTexture, font);
    children[leg_armor_cell_id] = std::make_unique<ItemCell>(
        cellPos, sf::Vector2f(static_cast<float>(cell_width), static_cast<float>(cell_height)), 0,
        0, itemSelectedTexture, font);
    children[weapon_cell_id] = std::make_unique<ItemCell>(
        cellPos, sf::Vector2f(static_cast<float>(cell_width), static_cast<float>(cell_height)), 0,
        0, itemSelectedTexture, font);
}

void InventoryDialog::initItemCells() {
    sf::Vector2f itemPos =
        sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) +
        first_item_position;
    for (int i = 1; i <= (num_of_rows * num_of_cols); i++) {
        children[inventory_cell_id_prefix + std::to_string(i)] = std::make_unique<ItemCell>(
            itemPos, sf::Vector2f(static_cast<float>(cell_width), static_cast<float>(cell_height)),
            0, 0, itemSelectedTexture, font);
    }
}

void InventoryDialog::updateItemCells() {
    int cell_num = 1;
    // fill cells with inventory items
    for (auto item : player.getInventory().getAllItems()) {
        auto& loadedItem = itemLoader.loadItemFromId(item.first);
        auto& itemCell = children[inventory_cell_id_prefix + std::to_string(cell_num++)];
        itemCell->updateContainedItem(loadedItem.getItemId(), loadedItem.getSprite(), item.second);
    }
    // reset empty cells
    for (int i = static_cast<int>(player.getInventory().getAllItems().size()) + 1;
         i < num_of_cols * num_of_rows; ++i) {
        auto& itemCell = children[inventory_cell_id_prefix + std::to_string(i)];
        itemCell->updateContainedItem(0, sf::Sprite(), 0);
    }
}

void InventoryDialog::updateArmorCells() {
    auto& equippedItems = player.getInventory().getEquippedItems();
    if (equippedItems.find(EquipmentSlot::HeadArmorSlot) != equippedItems.end()) {
        auto& headArmorCell = children[head_armor_cell_id];
        if (equippedItems.at(EquipmentSlot::HeadArmorSlot) != 0) {
            auto& headArmorItem =
                itemLoader.loadItemFromId(equippedItems.at(EquipmentSlot::HeadArmorSlot));
            headArmorCell->updateContainedItem(headArmorItem.getItemId(), headArmorItem.getSprite(),
                                               1);
        } else {
            headArmorCell->updateContainedItem(0, sf::Sprite(), 0);
        }
    }
    if (equippedItems.find(EquipmentSlot::BodyArmorSlot) != equippedItems.end()) {
        auto& bodyArmorCell = children[body_armor_cell_id];
        if (equippedItems.at(EquipmentSlot::BodyArmorSlot) != 0) {
            auto& bodyArmorItem =
                itemLoader.loadItemFromId(equippedItems.at(EquipmentSlot::BodyArmorSlot));
            bodyArmorCell->updateContainedItem(bodyArmorItem.getItemId(), bodyArmorItem.getSprite(),
                                               1);
        } else {
            bodyArmorCell->updateContainedItem(0, sf::Sprite(), 0);
        }
    }
    if (equippedItems.find(EquipmentSlot::LegArmorSlot) != equippedItems.end()) {
        auto& legArmorCell = children[leg_armor_cell_id];
        if (equippedItems.at(EquipmentSlot::LegArmorSlot) != 0) {
            auto& legArmorItem =
                itemLoader.loadItemFromId(equippedItems.at(EquipmentSlot::LegArmorSlot));
            legArmorCell->updateContainedItem(legArmorItem.getItemId(), legArmorItem.getSprite(),
                                              1);
        } else {
            legArmorCell->updateContainedItem(0, sf::Sprite(), 0);
        }
    }
    if (equippedItems.find(EquipmentSlot::WeaponSlot) != equippedItems.end()) {
        auto& weaponCell = children[weapon_cell_id];
        if (equippedItems.at(EquipmentSlot::WeaponSlot) != 0) {
            auto& weaponItem =
                itemLoader.loadItemFromId(equippedItems.at(EquipmentSlot::WeaponSlot));
            weaponCell->updateContainedItem(weaponItem.getItemId(), weaponItem.getSprite(), 1);
        } else {
            weaponCell->updateContainedItem(0, sf::Sprite(), 0);
        }
    }
}

void InventoryDialog::scaleInventoryUi(sf::Vector2f scaleVector) {
    inventoryGrid.setScale(scaleVector);
    playerRect.setScale(scaleVector);
    playerRect.setPosition(
        sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) +
        (player_char_position + player_char_padding) * scaleVector.x);
    scaleUiItemCells(scaleVector);
    scaleUiArmorCells(scaleVector);
    scaleUiItemInfoBox(scaleVector);
}

void InventoryDialog::scaleUiItemCells(const sf::Vector2f scaleVector) {
    int cell_num = 1;
    int row_num = 1;
    sf::Vector2f itemPos =
        sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left) +
        first_item_position * scaleVector.x;
    for (auto& child : children) {
        if (!child.first.starts_with(inventory_cell_id_prefix))
            continue;
        child.second->scaleByVector(scaleVector, itemPos);
        cell_num++;
        if (cell_num > num_of_cols) {
            itemPos.x =
                inventoryGrid.getGlobalBounds().left + first_item_position.x * scaleVector.x;
            itemPos.y = inventoryGrid.getGlobalBounds().top +

                        (first_item_position.y +
                         (static_cast<float>(cell_height) + spacing_between_cells.y) *

                             static_cast<float>(row_num)) *

                            scaleVector.y;
            row_num++;
            cell_num = 1;
        } else {
            itemPos.x += (static_cast<float>(cell_width) + spacing_between_cells.x) * scaleVector.x;
        }
    }
}

void InventoryDialog::scaleUiArmorCells(const sf::Vector2f scaleVector) {
    sf::Vector2f inventoryGridStartPos =
        sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left);
    children.at(head_armor_cell_id)
        ->scaleByVector(scaleVector,
                        inventoryGridStartPos + head_armor_cell_position * scaleVector.x);
    children.at(body_armor_cell_id)
        ->scaleByVector(scaleVector,
                        inventoryGridStartPos + body_armor_cell_position * scaleVector.x);
    children.at(leg_armor_cell_id)
        ->scaleByVector(scaleVector,
                        inventoryGridStartPos + leg_armor_cell_position * scaleVector.x);
    children.at(weapon_cell_id)
        ->scaleByVector(scaleVector, inventoryGridStartPos + weapon_cell_position * scaleVector.x);
}

void InventoryDialog::scaleUiItemInfoBox(const sf::Vector2f scaleVector) {
    sf::Vector2f inventoryGridStartPos =
        sf::Vector2f(inventoryGrid.getGlobalBounds().top, inventoryGrid.getGlobalBounds().left);
    itemInfoBox->scaleByVector(
        scaleVector, { inventoryGridStartPos.x,
                       inventoryGridStartPos.y + inventoryGrid.getSize().y * scaleVector.y });
}

bool InventoryDialog::isActive() const {
    return state == InventoryDialogState::Shown;
}

sf::Vector2f InventoryDialog::getScaleVector(const sf::RenderTarget& target) {
    auto inventorySizeComparedToWindow = target.getView().getSize().x - 100;
    float factorX;
    if (inventorySizeComparedToWindow > max_inventory_width) {
        factorX = max_inventory_width / inventoryGrid.getSize().x;
    } else {
        factorX = inventorySizeComparedToWindow / inventoryGrid.getSize().x;
    }
    return { factorX, factorX };
}

void InventoryDialog::handleEvent(const sf::Event& event) {
    // ignore events if inventory is not shown
    if (state == InventoryDialogState::Hidden) {
        return;
    }
    auto& playerInventory = player.getInventory();
    for (auto& child : children) {
        child.second->handleEvent(event);
        if (child.second->isActive()) {
            if (active_item_cell.empty()) {
                active_item_cell = child.first;
            } else if (child.first != active_item_cell) {
                children.at(active_item_cell)->resetState();
                active_item_cell = child.first;
            }
            auto containedItemId = child.second->getContainedItemId();
            if (containedItemId != 0) {
                active_item_cell = child.first;
                auto& item = itemLoader.loadItemFromId(child.second->getContainedItemId());
                if (itemInfoBox->getContainedItemId() != item.getItemId()) {
                    itemInfoBox->showItemInfo(item.getItemId(), sf::Sprite(item.getSprite()),
                                              sf::Vector2f(static_cast<float>(cell_width),
                                                           static_cast<float>(cell_height)),
                                              item.getItemDescription(),
                                              item.getItemEffectDescription());
                }
                if (child.first.starts_with(inventory_cell_id_prefix)) {
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::E &&
                        playerInventory.canUseItem(item.getItemId())) {
                        item.useItem(player);
                        child.second->resetState();
                    }
                } else if (child.first.starts_with(equipment_cell_id_prefix)) {
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::E) {
                        playerInventory.unequipItem(containedItemId);
                        item.unequipped(player);
                        child.second->resetState();
                    }
                }
            }
        }
    }
    updateItemCells();
    updateArmorCells();
    isScaled = false;
}

void InventoryDialog::resetState() {
    state = InventoryDialogState::Hidden;
}

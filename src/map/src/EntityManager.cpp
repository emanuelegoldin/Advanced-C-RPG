#include "../include/EntityManager.h"

EntityManager::EntityManager(const ItemLoader& itemLoader, const ResourceLoader& resourceLoader,
                             const SfxService& sfxService)
                             : item_loader(itemLoader),
                               resource_loader(resourceLoader),
                               sfx_service(sfxService) {
}


void EntityManager::loadEntitiesFromLayerObjects(const std::vector<LayerObject>& layerObjects, const config::Config& slime_config, const config::Config& boney_config) {
    for(const LayerObject& layerObject : layerObjects) {
        loadEntityFromLayerObject(layerObject, slime_config, boney_config);
    }
}

void EntityManager::loadEntityFromLayerObject(const LayerObject& layerObject, const config::Config& slime_config, const config::Config& boney_config) {
    const auto& objectClass = layerObject.getObjectClass();
    if (entity_type_mapping.find(objectClass) == entity_type_mapping.end()) {
        throw std::logic_error("Can not find entity type: " + objectClass);
    }
    switch (entity_type_mapping.at(objectClass)) {
        case EntityType::EntityItem:
            instantiateItem(layerObject);
            break;
        case EntityType::EntityEnemy:
            instantiateEnemy(layerObject, slime_config);
            break;
        case EntityType::EntityNPC:
            instantiateNPC(layerObject, boney_config);
            break;
        case EntityType::EntitySpawn:
            instantiateSpawnPoint(layerObject);
            break;
        default:
            break;
    }
}

void EntityManager::instantiateItem(const LayerObject& layerObject) {
    Item item = item_loader.loadItemFromId(layerObject.getSpecifierId());
    item.getSprite().setPosition(layerObject.getX(), layerObject.getY());
    item.setSpecifier(layerObject.getSpecifierId());
    item.setGlobalMapId(layerObject.getId());
    auto item_ptr = std::make_unique<Item>(item);
    items.emplace_back(*item_ptr);
    entity_map[EntityType::EntityItem][layerObject.getId()] = std::move(item_ptr);
}

void EntityManager::instantiateEnemy(const LayerObject& layerObject, const config::Config& slime_config) {
    auto enemy = std::make_unique<Slime>(slime_config, resource_loader, sfx_service);
    enemy->setPosition(layerObject.getX(), layerObject.getY());
    enemy->setQuestId(layerObject.getQuestId().value_or(0));
    enemy->setSpecifier(layerObject.getSpecifierId());
    enemy->setGlobalMapId(layerObject.getId());
    enemies.emplace_back(*enemy);
    entity_map[EntityType::EntityEnemy][layerObject.getId()] = std::move(enemy);
}

void EntityManager::instantiateNPC(const LayerObject& layerObject, const config::Config& config) {
    std::unique_ptr<NPC> npc;
    if (layerObject.getSpecifierId() == config.value<int>({ "npc", "id" })) {
        npc = std::make_unique<Boney>(config, resource_loader, sfx_service);
    }
    npc->setPosition(layerObject.getX(), layerObject.getY());
    npc->setSpecifier(layerObject.getSpecifierId());
    npc->setGlobalMapId(layerObject.getId());
    npcs.emplace_back(*npc);
    entity_map[EntityType::EntityNPC][layerObject.getId()] = std::move(npc);
}

void EntityManager::instantiateSpawnPoint(const LayerObject& layerObject) {
    player_spawn = { layerObject.getX(), layerObject.getY() };
}

void EntityManager::addEntity(std::unique_ptr<Entity> entity) {
    entity_map[entity->getEntityType()][entity->getGlobalMapId()] = std::move(entity);
}

sf::Vector2f& EntityManager::getDefaultPlayerSpawn() {
    return player_spawn;
}

std::optional<std::reference_wrapper<std::unordered_map<uint32_t, std::unique_ptr<Entity>>>> EntityManager::getEntitiesByType(EntityType type) {
    if (entity_map.contains(type)) {
        return entity_map.at(type);
    }
    return std::nullopt;
}

std::optional<std::unique_ptr<Entity>> EntityManager::getEntityById(uint32_t globalMapId) {
    for (auto &entity_type_map : entity_map) {
        if (entity_type_map.second.contains(globalMapId)) {
            return std::move(entity_map.at(entity_type_map.first).at(globalMapId));
        }
    }
    return std::nullopt;
}

void EntityManager::removeEntityWithId(uint32_t globalMapId) {
    for (auto &entity_type_map : entity_map) {
        if (entity_type_map.second.contains(globalMapId)) {
            entity_map.at(entity_type_map.first).erase(globalMapId);
        }
    }
}

void EntityManager::clearEntitiesOfType(EntityType entityType) {
    if (entity_map.contains(entityType)) {
        entity_map.at(entityType).clear();
    }
}

const std::unordered_map<EntityType, std::unordered_map<uint32_t, std::unique_ptr<Entity>>>& EntityManager::getAllEntitiesMap() const {
    return entity_map;
}

size_t EntityManager::getNumberOfEntities() const {
    size_t count = 0;
    for (auto &entity_type_map : entity_map) {
        count += entity_type_map.second.size();
    }
    return count;
}

std::vector<std::reference_wrapper<Enemy>>& EntityManager::getEnemies() {
    return enemies;
}

std::vector<std::reference_wrapper<Item>>& EntityManager::getItems() {
    return items;
}

std::vector<std::reference_wrapper<NPC>>& EntityManager::getNPCs() {
    return npcs;
}

EntityManager::~EntityManager() = default;

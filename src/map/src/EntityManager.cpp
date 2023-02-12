#include "EntityManager.h"

EntityManager::EntityManager(const ItemLoader& itemLoader, const ResourceLoader& resourceLoader,
                             const SfxService& sfxService)
    : item_loader(itemLoader), resource_loader(resourceLoader), sfx_service(sfxService) {}

void EntityManager::loadEntitiesFromLayerObjects(
    const std::vector<LayerObject>& layerObjects,
    const std::unordered_map<std::string, config::Config>& entityConfigs) {
    for (const LayerObject& layerObject : layerObjects) {
        loadEntityFromLayerObject(layerObject, entityConfigs);
    }
}

void EntityManager::loadEntityFromLayerObject(
    const LayerObject& layerObject,
    const std::unordered_map<std::string, config::Config>& entityConfigs) {
    const auto& objectClass = layerObject.getObjectClass();
    if (entity_type_mapping.find(objectClass) == entity_type_mapping.end()) {
        throw std::logic_error("Can not find entity type: " + objectClass);
    }
    switch (entity_type_mapping.at(objectClass)) {
        case EntityType::EntityItem: instantiateItem(layerObject); break;
        case EntityType::EntityEnemy: instantiateEnemy(layerObject, entityConfigs); break;
        case EntityType::EntityNPC: instantiateNPC(layerObject, entityConfigs); break;
        case EntityType::EntitySpawn: instantiateSpawnPoint(layerObject); break;
        default: break;
    }
}

void EntityManager::instantiateItem(const LayerObject& layerObject) {
    Item item = item_loader.loadItemFromId(layerObject.getSpecifierId());
    auto item_object = std::make_unique<ItemObject>(item.getItemId(), item.getItemName(),
                                                    sfx_service, std::nullopt, item.getSprite());
    setStandardProperties(*item_object, layerObject);
    items.emplace_back(*item_object);
    all_entities.emplace_back(std::move(item_object));
}

void EntityManager::instantiateEnemy(
    const LayerObject& layerObject,
    const std::unordered_map<std::string, config::Config>& entityConfigs) {
    std::unique_ptr<Enemy> enemy;
    if (enemy_specifiers.contains(layerObject.getSpecifierId())) {
        auto& enemyName = enemy_specifiers.at(layerObject.getSpecifierId());
        auto& enemy_config = entityConfigs.at(enemyName);
        if (enemyName == "finalBoss") {
            enemy = std::make_unique<FinalBoss>(enemy_config, resource_loader, sfx_service);
        } else if (enemyName == "midBoss") {
            enemy = std::make_unique<MidBoss>(enemy_config, resource_loader, sfx_service);
        } else {
            enemy = std::make_unique<Slime>(enemy_config, resource_loader, sfx_service);
        }
    } else {
        throw std::logic_error("Enemy type is not specified");
    }
    enemy->setQuestId(layerObject.getQuestId());
    setStandardProperties(*enemy, layerObject);
    enemies.emplace_back(*enemy);
    all_entities.emplace_back(std::move(enemy));
}

void EntityManager::instantiateNPC(
    const LayerObject& layerObject,
    const std::unordered_map<std::string, config::Config>& entityConfigs) {
    std::unique_ptr<NPC> npc;
    if (npc_specifiers.contains(layerObject.getSpecifierId())) {
        auto& npcName = npc_specifiers.at(layerObject.getSpecifierId());
        auto& npc_config = entityConfigs.at(npcName);
        if (npcName == "boney") {
            npc = std::make_unique<QuestNPC>(npc_config, resource_loader, sfx_service);
        } else {
            npc = std::make_unique<NPC>(npc_config, resource_loader, sfx_service);
        }
    } else {
        throw std::logic_error("NPC type is not specified");
    }
    setStandardProperties(*npc, layerObject);
    npcs.emplace_back(*npc);
    all_entities.emplace_back(std::move(npc));
}

void EntityManager::instantiateSpawnPoint(const LayerObject& layerObject) {
    player_spawn = { layerObject.getX(), layerObject.getY() };
}

void EntityManager::setStandardProperties(GameObject& entity, const LayerObject& layerObject) {
    entity.setPosition(layerObject.getX(), layerObject.getY());
    entity.setSpecifier(layerObject.getSpecifierId());
    entity.setGlobalMapId(layerObject.getId());
}

void EntityManager::addEntity(std::unique_ptr<GameObject> entity) {
    all_entities.emplace_back(std::move(entity));
}

sf::Vector2f& EntityManager::getDefaultPlayerSpawn() {
    return player_spawn;
}

std::optional<std::reference_wrapper<GameObject>> EntityManager::getEntityById(int globalMapId) {
    for (auto &entity : all_entities) {
        if (entity->getGlobalMapId() == globalMapId) {
            return *entity;
        }
    }
    return std::nullopt;
}

const std::vector<std::unique_ptr<GameObject>>& EntityManager::getAllEntities() const {
    return all_entities;
}

size_t EntityManager::getNumberOfEntities() const {
    return all_entities.size();
}

const std::vector<std::reference_wrapper<Enemy>>& EntityManager::getEnemies() {
    return enemies;
}

const std::vector<std::reference_wrapper<ItemObject>>& EntityManager::getItems() {
    return items;
}

const std::vector<std::reference_wrapper<NPC>>& EntityManager::getNPCs() {
    return npcs;
}

EntityManager::~EntityManager() = default;

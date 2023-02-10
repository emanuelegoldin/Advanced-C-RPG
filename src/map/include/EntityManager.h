#pragma once

#include "enemies/Slime.h"
#include "npcs/Boney.h"
#include "LayerObject.h"
#include "ItemLoader.h"
#include <iostream>

class EntityManager {
private:
    std::unordered_map<std::string, EntityType> entity_type_mapping {
            {"item", EntityType::EntityItem},
            {"enemy", EntityType::EntityEnemy},
            {"npc", EntityType::EntityNPC},
            {"spawn", EntityType::EntitySpawn}
    };
    // EntityType: { GlobalMapId: Entity }
    std::unordered_map<EntityType, std::unordered_map<uint32_t, std::unique_ptr<Entity>>> entity_map;
    std::vector<std::reference_wrapper<Enemy>> enemies;
    std::vector<std::reference_wrapper<NPC>> npcs;
    std::vector<std::reference_wrapper<Item>> items;

    sf::Vector2f player_spawn;
    const ItemLoader& item_loader;
    const ResourceLoader& resource_loader;
    const SfxService& sfx_service;
public:
    EntityManager(const ItemLoader& itemLoader, const ResourceLoader& resourceLoader,
                  const SfxService& sfxService);
    ~EntityManager();

    void loadEntitiesFromLayerObjects(const std::vector<LayerObject>& layerObjects, const config::Config& slime_config,
                                      const config::Config& boney_config);
    void loadEntityFromLayerObject(const LayerObject& layerObject, const config::Config& slime_config,
                                   const config::Config& boney_config);
    void instantiateItem(const LayerObject& layerObject);
    void instantiateEnemy(const LayerObject& layerObject, const config::Config& slime_config);
    void instantiateNPC(const LayerObject& layerObject, const config::Config& boney_config);
    void instantiateSpawnPoint(const LayerObject& layerObject);
    void addEntity(std::unique_ptr<Entity> entity);
    sf::Vector2f& getDefaultPlayerSpawn();
    std::optional<std::reference_wrapper<std::unordered_map<uint32_t, std::unique_ptr<Entity>>>> getEntitiesByType(EntityType type);
    std::optional<std::unique_ptr<Entity>> getEntityById(uint32_t globalMapId);
    void removeEntityWithId(uint32_t globalEntityId);
    void clearEntitiesOfType(EntityType entityType);
    const std::unordered_map<EntityType, std::unordered_map<uint32_t, std::unique_ptr<Entity>>>& getAllEntitiesMap() const;
    size_t getNumberOfEntities() const;
    std::vector<std::reference_wrapper<Enemy>>& getEnemies();
    std::vector<std::reference_wrapper<Item>>& getItems();
    std::vector<std::reference_wrapper<NPC>>& getNPCs();
};

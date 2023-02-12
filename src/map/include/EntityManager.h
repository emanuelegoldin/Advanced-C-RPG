#pragma once

#include "GameConfig.h"
#include "ItemLoader.h"
#include "ItemObject.h"
#include "LayerObject.h"
#include "enemies/FinalBoss.h"
#include "enemies/MidBoss.h"
#include "enemies/Slime.h"
#include "npcs/QuestNPC.h"

class EntityManager {
  private:
    enum class EntityType { EntityItem, EntityEnemy, EntityNPC, EntitySpawn };

    std::vector<std::unique_ptr<GameObject>> all_entities;
    std::vector<std::reference_wrapper<Enemy>> enemies;
    std::vector<std::reference_wrapper<NPC>> npcs;
    std::vector<std::reference_wrapper<ItemObject>> items;

    sf::Vector2f player_spawn;
    const ItemLoader& item_loader;
    const ResourceLoader& resource_loader;
    const SfxService& sfx_service;

    static inline const std::unordered_map<std::string, EntityType> entity_type_mapping{
        { "item", EntityType::EntityItem },
        { "enemy", EntityType::EntityEnemy },
        { "npc", EntityType::EntityNPC },
        { "spawn", EntityType::EntitySpawn }
    };
    static inline const std::map<int, std::string> enemy_specifiers = {
        { 1, "slime" }, { 2, "strongSlime" }, { 3, "midBoss" }, { 4, "finalBoss" }
    };

    static inline const std::map<int, std::string> npc_specifiers = {
        { 1, "boney" }, { 2, "ribbey" }, { 3, "skulley" }, { 4, "lorey" },
        { 5, "shin" },  { 6, "boujee" }, { 7, "psychey" }, { 8, "twisty" }
    };

    static void setStandardProperties(GameObject& entity, const LayerObject& layerObject);

  public:
    EntityManager(const ItemLoader& itemLoader, const ResourceLoader& resourceLoader,
                  const SfxService& sfxService);
    ~EntityManager();

    void loadEntitiesFromLayerObjects(
        const std::vector<LayerObject>& layerObjects,
        const std::unordered_map<std::string, config::Config>& entityConfigs);
    void
    loadEntityFromLayerObject(const LayerObject& layerObject,
                              const std::unordered_map<std::string, config::Config>& entityConfigs);
    void instantiateItem(const LayerObject& layerObject);
    void instantiateEnemy(const LayerObject& layerObject,
                          const std::unordered_map<std::string, config::Config>& entityConfigs);
    void instantiateNPC(const LayerObject& layerObject,
                        const std::unordered_map<std::string, config::Config>& entityConfigs);
    void instantiateSpawnPoint(const LayerObject& layerObject);
    void addEntity(std::unique_ptr<GameObject> entity);
    sf::Vector2f& getDefaultPlayerSpawn();
    std::optional<std::reference_wrapper<GameObject>> getEntityById(int globalMapId);
    const std::vector<std::unique_ptr<GameObject>>& getAllEntities() const;
    size_t getNumberOfEntities() const;
    const std::vector<std::reference_wrapper<Enemy>>& getEnemies();
    const std::vector<std::reference_wrapper<ItemObject>>& getItems();
    const std::vector<std::reference_wrapper<NPC>>& getNPCs();
};

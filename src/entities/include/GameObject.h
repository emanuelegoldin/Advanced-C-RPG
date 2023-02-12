#pragma once

#include "Animation.h"
#include "Config.h"
#include "ResourceLoader.h"
#include "SfxService.h"

#include "Saveable.h"

class GameObject : public Saveable {
  protected:
    const std::string name;
    bool animate_ = true;
    sf::FloatRect lastPosition;
    sf::Sprite sprite;
    std::unordered_map<std::string, Animation> animations;
    const SfxService& sfxService;
    sf::Sound sfx;
    int specifier = 0;
    int global_map_id = 0;
    uint32_t quest_id_ = 0;

protected:

    void loadAnimations(const std::optional<const config::ConfigTable>& animation_config);
    AnimationResult updateAnimation(sf::Time dTime, const std::string& animation);
    void playSfx(const std::string& sfxName);

  public:
    GameObject([[maybe_unused]] const config::Config& initialValues,
               [[maybe_unused]] const ResourceLoader& loader, const SfxService& sfxService);
    GameObject([[maybe_unused]] const config::ConfigTable& initialValues,
               [[maybe_unused]] const ResourceLoader& loader, const SfxService& sfxService);
    GameObject(std::string name, const SfxService& sfxService,
               const std::optional<const config::ConfigTable>& animations,
               const sf::Texture& texture, sf::IntRect textureRect = sf::IntRect());
    GameObject(std::string name, const SfxService& sfxService,
               const std::optional<const config::ConfigTable>& animations,
               sf::Sprite entitySprite);
    virtual ~GameObject() = default;

    virtual sf::Vector2f getPosition() const;
    virtual void setPosition(float x, float y);
    virtual void setPosition(sf::Vector2f position);
    void setLastPosition(float x, float y);
    void setLastPosition(sf::Vector2f position);
    virtual sf::FloatRect getGlobalBounds() const;
    sf::Vector2i getGridPosition(int gridSize) const;
    const sf::FloatRect& getLastPosition() const;
    const sf::Sprite& getSprite() const;
    float rotation() const;
    void scaleSprite(sf::Vector2f scale);

    virtual void update(sf::Time dTime) = 0;
    virtual void render(sf::RenderTarget& target) const = 0;
    virtual void move(sf::Time dTime) = 0;

    const std::string& getName() const;
    void disableAnimation();
    void enableAnimation();
    bool isAnimationActive() const;
    int getSpecifier() const;
    void setSpecifier(int specifier);
    int getGlobalMapId() const;
    void setGlobalMapId(int globalEntityId);
    virtual bool isOnMap() const;
    virtual void setQuestId(uint32_t questId);
    virtual uint32_t getQuestId();

    virtual void saveTo(config::ConfigTable& target) const override;
    virtual void loadFrom(const config::ConfigTable& config) override;
};

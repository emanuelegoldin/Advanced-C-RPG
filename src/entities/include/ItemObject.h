#pragma once

#include "GameObject.h"

class ItemObject : public GameObject {
private:
    uint32_t item_id;
    bool is_picked_up;
public:
    ItemObject(uint32_t itemId, const std::string& itemName, const SfxService& sfxService,
               const std::optional<std::reference_wrapper<config::ConfigTable>>& animations,
               sf::Sprite sprite);
    ~ItemObject() override;

    bool isOnMap() const override;
    void update(sf::Time dTime) override;
    void render(sf::RenderTarget &target) const override;
    void move(sf::Time dTime) override;
    void saveTo(config::ConfigTable &target) const override;
    void loadFrom(const config::ConfigTable &config) override;

    sf::Sprite& getSprite();
    void setIsPickedUp(bool state);
};

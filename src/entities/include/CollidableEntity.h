#ifndef COLLIDABLEENTITY_H
#define COLLIDABLEENTITY_H

#include "Entity.h"
#include "Hitbox.h"

#include "Config.h"
#include "ResourceLoader.h"

class CollidableEntity : public Entity {
  protected:
    Hitbox hitbox;

  public:
    CollidableEntity();
    CollidableEntity([[maybe_unused]] const config::Config& initialValues,
                     [[maybe_unused]] const ResourceLoader& loader);

    void initHitbox(sf::Vector2f position, sf::Vector2f offset, sf::Vector2f size);
    void renderHitbox(sf::RenderTarget& target);

    sf::Vector2f getPosition() const override;
    void setPosition(float x, float y) override;
    void setPosition(sf::Vector2f position) override;
    sf::FloatRect getGlobalBounds() const override;
};

#endif

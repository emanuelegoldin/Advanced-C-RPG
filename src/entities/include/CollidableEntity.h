#ifndef COLLIDABLEENTITY_H
#define COLLIDABLEENTITY_H

#include "Entity.h"

class CollidableEntity
        : public Entity {
protected:
    Hitbox hitbox;

public:
    CollidableEntity();

    void initHitbox(sf::Vector2f position, sf::Vector2f offset, sf::Vector2f size);
    void renderHitbox(sf::RenderTarget &target);

    sf::Vector2f getPosition() const override;
    void setPosition(float x, float y) override;
    void setPosition(sf::Vector2f position) override;
    sf::FloatRect getGlobalBounds() const override;

};

#endif

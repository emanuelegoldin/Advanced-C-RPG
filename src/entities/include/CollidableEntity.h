#ifndef COLLIDABLEENTITY_H
#define COLLIDABLEENTITY_H

#include "Entity.h"

class CollidableEntity
        : public Entity {
protected:
    Hitbox hitbox;

public:
    CollidableEntity();

    void initHitbox(const sf::Vector2f &position, const sf::Vector2f &offset, const sf::Vector2f &size);

    const sf::Vector2f &getPosition() const override;
    void setPosition(const float &x, const float &y) override;
    void setPosition(const sf::Vector2f &position) override;
    sf::FloatRect getGlobalBounds() const override;

};

#endif

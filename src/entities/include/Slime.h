#ifndef SLIME_H
#define SLIME_H

#include "Entity.h"

class Slime : public Entity {
  public:
    uint32_t hp;
    bool defeated = false;

  public:
    Slime();
    Slime(const config::Config& initialValues, const ResourceLoader& loader);

    void setDefeated();
    bool isDefeated() const;

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) const override;
    void move(sf::Time dTime) override;
};

#endif
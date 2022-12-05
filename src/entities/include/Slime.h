#ifndef SLIME_H
#define SLIME_H

#include "BehaviorTree.h"
#include "Entity.h"
#include <string>
#include <unordered_map>


struct Stats {
    uint32_t hp;
};

class Slime : public Entity {
  private:
    void initBehavior();

  public:
    Stats stats_;
    std::unordered_map<std::string, BehaviorTree> behaviors_;

  public:
    Slime();
    Slime(const config::Config& initialValues, const ResourceLoader& loader);

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void move(sf::Time dTime) override;
};

#endif
#include "Slime.h"
#include "ResourcePath.h"
Slime::Slime() : Entity() {
    const ResourcePath path{ "assets/characters/slime.png" };
    if (this->texture.loadFromFile(path.path().string(), sf::IntRect(0, 0, 40, 40))) {
        this->sprite.setTexture(texture);
    }
}

void Slime::update([[maybe_unused]] const float& dTime) {}

void Slime::render(sf::RenderTarget& target) {
    target.draw(this->sprite);
}

void Slime::move([[maybe_unused]] const float& x, [[maybe_unused]] const float& y,
                 [[maybe_unused]] const float& dTime){};
#include "Slime.h"

Slime::Slime() : Entity() {}

Slime::Slime(const config::Config& initialValues, const ResourceLoader& loader)
    : Entity(initialValues, loader), hp(initialValues.value<uint32_t>({ "slime", "hp" })) {}

void Slime::setDefeated() {
    defeated = true;
}

bool Slime::isDefeated() const {
    return defeated;
}

void Slime::update([[maybe_unused]] sf::Time dTime) {}

void Slime::render(sf::RenderTarget& target) const {
    if (!defeated) {
        target.draw(sprite);
    }
}

void Slime::move([[maybe_unused]] sf::Time dTime) {}

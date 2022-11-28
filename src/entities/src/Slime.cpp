#include "Slime.h"

Slime::Slime() : Entity() {}

Slime::Slime(const config::Config& initialValues, const ResourceLoader& loader)
    : Entity(initialValues, loader), hp(initialValues.value<uint32_t>({ "slime", "hp" })) {}

void Slime::update([[maybe_unused]] sf::Time dTime) {}

void Slime::render(sf::RenderTarget& target) {
    target.draw(this->sprite);
}

void Slime::move([[maybe_unused]] sf::Time dTime) {}

#include "Slime.h"

Slime::Slime() : Entity() {}

Slime::Slime(const config::Config& initialValues, const ResourceLoader& loader)
    : Entity(initialValues, loader), hp(initialValues.value<uint32_t>({ "slime", "hp" })) {}

void Slime::render(sf::RenderTarget& target) {
    target.draw(this->sprite);
}

void Slime::update([[maybe_unused]] sf::Time dTime) {}

void Slime::move([[maybe_unused]] float x, [[maybe_unused]] float y,
                 [[maybe_unused]] sf::Time dTime){};

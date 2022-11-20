#include "Slime.h"
#include "ResourcePath.h"

Slime::Slime() : Entity() {}

Slime::Slime(const config::Config& initialValues, ResourceLoader& loader)
    : Entity(initialValues, loader), hp(initialValues.value<uint32_t>({ "slime", "hp" })) {}

void Slime::update([[maybe_unused]] const float& dTime) {}

void Slime::render(sf::RenderTarget& target) {
    target.draw(this->sprite);
}

void Slime::move([[maybe_unused]] const float& x, [[maybe_unused]] const float& y,
                 [[maybe_unused]] const float& dTime){};
#include "UiComponent.h"

UiComponent::UiComponent() = default;

UiComponent::~UiComponent() = default;

void UiComponent::renderSelfAndChildren(sf::RenderTarget& target) {
    this->render(target);
    for (auto& child : this->children) {
        child.second->render(target);
    }
}

std::unique_ptr<UiComponent>
UiComponent::findChildById(const std::string& id) { // NOLINT(misc-no-recursion)
    for (auto& child : this->children) {
        if (child.first == id) {
            return std::move(child.second);
        }
        return child.second->findChildById(id);
    }
    return nullptr;
}

void UiComponent::scaleByVector([[maybe_unused]] sf::Vector2f scaleVector, [[maybe_unused]] sf::Vector2f newPosition) {}

uint32_t UiComponent::getContainedItemId() {
    return 0;
}

void UiComponent::updateContainedItem([[maybe_unused]] const uint32_t itemId, [[maybe_unused]] const sf::Sprite& sprite, [[maybe_unused]] uint32_t quantity) {}

void UiComponent::handleEvent([[maybe_unused]] const sf::Event &event) {}

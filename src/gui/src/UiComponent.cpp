#include "UiComponent.h"

UiComponent::UiComponent()
= default;

UiComponent::~UiComponent()
= default;

void UiComponent::renderSelfAndChildren(sf::RenderTarget &target) {
    this->render(target);
    for (auto &child: this->children) {
        child.second->render(target);
    }
}

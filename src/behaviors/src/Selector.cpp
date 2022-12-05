#include "Selector.h"

Selector::Selector() : Composite() {}

Selector::~Selector() {}

Node::Status Selector::update() {
    for (auto& child : children_) {
        auto status = child->tick();
        if (status != Status::FAILURE)
            return status;
    }
    return Status::FAILURE;
}
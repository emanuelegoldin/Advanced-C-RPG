#include "BehaviorTree.h"

BehaviorTree::BehaviorTree() {}

BehaviorTree::~BehaviorTree() {}

void BehaviorTree::setRoot(std::unique_ptr<Node> root) {
    root_ = std::move(root);
}

Node::Status BehaviorTree::update() {
    return root_->tick();
}

BehaviorTree& BehaviorTree::operator=(BehaviorTree other) {
    root_ = std::move(other.root_);
    return *this;
}
#pragma once

#include <functional>
#include <memory>
#include <optional>

#include "Node.h"

template <class BehaviorType, class ContextType> class BehaviorTree {
    using NodeType = Node<BehaviorType, ContextType>;

  private:
    std::unique_ptr<NodeType> root_;
    std::optional<NodeType*> current_;

    static NodeType* chooseAction(NodeType* start, const ContextType& info);

  public:
    BehaviorType& chooseAction(const ContextType& info);
    std::optional<std::reference_wrapper<BehaviorType>> currentAction() const;
    void reset();
    void setRoot(std::unique_ptr<NodeType>&& new_root);
};

template <class N, class C> N& BehaviorTree<N, C>::chooseAction(const C& info) {
    if (!current_.has_value() || current_.value()->isFinished()) {
        NodeType* start = root_.get();

        if (current_.has_value()) {
            NodeType* curr = current_.value();

            if (curr->hasNext()) {
                start = curr->next(info).value();
            }

            curr->reset();
        }

        current_ = BehaviorTree<N, C>::chooseAction(start, info);
    }

    NodeType* current_node = current_.value();
    current_node->increaseTick();
    return current_node->content();
}

template <class N, class C>
std::optional<std::reference_wrapper<N>> BehaviorTree<N, C>::currentAction() const {
    return current_.has_value() ? current_.value()->content()
                                : std::optional<std::reference_wrapper<N>>();
}

template <class N, class C> void BehaviorTree<N, C>::reset() {
    current_.reset();
}

template <class N, class C> void BehaviorTree<N, C>::setRoot(std::unique_ptr<NodeType>&& new_root) {
    root_ = std::move(new_root);
}

template <class N, class C>
Node<N, C>* BehaviorTree<N, C>::chooseAction(NodeType* start, const C& info) {
    NodeType* cursor = start;
    while (cursor != nullptr && cursor->isConditionalNode()) {
        cursor = cursor->next(info).value();
    }

    return cursor;
}

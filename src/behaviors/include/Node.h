#pragma once

#include <memory>
#include <optional>
#include <vector>

template <class BehaviorType, class ContextType> class Node {
  private:
    std::vector<std::unique_ptr<Node>> children_;
    uint32_t tick_count_;

    std::unique_ptr<BehaviorType> content_;

  public:
    Node(std::unique_ptr<BehaviorType>&& content);

    std::optional<Node*> next(const ContextType& c);
    void reset();
    void increaseTick();
    void addChild(std::unique_ptr<Node>&& child);

    bool isConditionalNode() const;
    bool isFinished() const;
    bool hasNext() const;
    uint32_t tickCount() const;

    BehaviorType& content();
    const BehaviorType& content() const;
};

template <class T, class C>
Node<T, C>::Node(std::unique_ptr<T>&& content)
    : children_{}, tick_count_{ 0 }, content_{ std::move(content) } {}

template <class T, class C> std::optional<Node<T, C>*> Node<T, C>::next(const C& c) {
    return hasNext() ? children_.at(content_->nextIndex(c)).get() : std::optional<Node<T, C>*>();
}

template <class T, class C> void Node<T, C>::reset() {
    tick_count_ = 0;
    content_->reset();
}

template <class T, class C> void Node<T, C>::increaseTick() {
    tick_count_++;
}

template <class T, class C> void Node<T, C>::addChild(std::unique_ptr<Node>&& child) {
    children_.emplace_back(std::move(child));
}

template <class T, class C> bool Node<T, C>::isConditionalNode() const {
    return content_->isConditional();
}

template <class T, class C> bool Node<T, C>::isFinished() const {
    return content_->isFinished(tick_count_);
}

template <class T, class C> bool Node<T, C>::hasNext() const {
    return !children_.empty();
}

template <class T, class C> uint32_t Node<T, C>::tickCount() const {
    return tick_count_;
}

template <class T, class C> T& Node<T, C>::content() {
    return *content_;
}

template <class T, class C> const T& Node<T, C>::content() const {
    return *content_;
}

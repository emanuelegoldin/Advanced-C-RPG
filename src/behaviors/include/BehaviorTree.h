#ifndef BEHAVIORTREE_H
#define BEHAVIORTREE_H

#include "Node.h"
#include <memory>

class BehaviorTree : public Node {
  private:
    std::unique_ptr<Node> root_;

  public:
    BehaviorTree();
    BehaviorTree(BehaviorTree&&) = default;
    ~BehaviorTree();

    void setRoot(std::unique_ptr<Node> root);
    virtual Node::Status update() override;
    BehaviorTree& operator=(BehaviorTree other);
};

#endif
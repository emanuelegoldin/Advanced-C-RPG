#ifndef COMPOSITE_H
#define COMPOSITE_H

#include "Node.h"
#include <memory>
#include <vector>

class Composite : public Node {
  private:
  public:
    Composite();
    ~Composite();

    void insert(std::unique_ptr<Node> child);
    virtual Node::Status update() override = 0;

  protected:
    std::vector<std::unique_ptr<Node>> children_;
};

inline Composite::Composite() : Node(){};

inline Composite::~Composite(){};

inline void Composite::insert(std::unique_ptr<Node> child) {
    children_.push_back(std::move(child));
};

#endif
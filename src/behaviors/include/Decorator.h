#ifndef DECORATOR_H
#define DECORATOR_H

#include "Node.h"
#include <memory>

class Decorator : public Node {
  private:
  public:
    Decorator();
    ~Decorator();

    void setChild(std::unique_ptr<Node> child);
    virtual Node::Status update() override = 0;

  protected:
    std::unique_ptr<Node> child_;
};

inline Decorator::Decorator(){};

inline Decorator::~Decorator(){};

inline void Decorator::setChild(std::unique_ptr<Node> child) {
    child_ = std::move(child);
};

#endif
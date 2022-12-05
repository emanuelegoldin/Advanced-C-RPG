#ifndef LEAF_H
#define LEAF_H

#include "Node.h"

class Leaf : public Node {
  private:
  public:
    Leaf();
    ~Leaf();

    virtual Node::Status update() override = 0;
};

inline Leaf::Leaf(){};

inline Leaf::~Leaf(){};

#endif
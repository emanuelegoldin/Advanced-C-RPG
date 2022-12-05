#ifndef SELECTOR_H
#define SELECTOR_H

#include "Composite.h"

class Selector final : public Composite {
  private:
  public:
    Selector();
    ~Selector();

    virtual Node::Status update() override;
};

#endif
#ifndef SUCCEEDER_H
#define SUCCEEDER_H

#include "Decorator.h"

class Succeeder final : public Decorator {
  private:
  public:
    Succeeder();
    ~Succeeder();

    virtual Node::Status update() override;
};

#endif
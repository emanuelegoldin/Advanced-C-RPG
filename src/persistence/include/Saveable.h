#pragma once

#include <string>

#include "Config.h"

class Saveable {
  protected:
    ~Saveable() {}

  public:
    virtual void saveTo(config::ConfigTable& target) const = 0;
    virtual void loadFrom(const config::ConfigTable& config) = 0;
};

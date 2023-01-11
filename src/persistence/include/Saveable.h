#pragma once

#include <string>

#include "Config.h"

class Saveable {
  public:
    virtual void saveTo(config::Config& target) const = 0;
    virtual void loadFrom(const config::Config& config) const = 0;
};

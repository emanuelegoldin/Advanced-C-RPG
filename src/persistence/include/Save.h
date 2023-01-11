#pragma once

#include <filesystem>
#include <string>

#include "Saveable.h"

class Save {
  private:
    const std::filesystem::path save_path_;

  public:
    explicit Save(const std::filesystem::path& save_path);

    void save(const Saveable& saveable, const std::string& filename) const;
    void load(const Saveable& target, const std::string& filename) const;
};

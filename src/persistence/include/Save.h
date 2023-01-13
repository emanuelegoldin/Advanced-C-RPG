#pragma once

#include <filesystem>
#include <string>

#include "Saveable.h"

class Save {
  private:
    const std::filesystem::path save_path_;

  public:
    explicit Save(const std::filesystem::path& save_path);

    bool exists() const;
    const std::filesystem::path& path() const;
    void save(const Saveable& saveable, const std::string& filename) const;
    void load(Saveable& target, const std::string& filename) const;
};

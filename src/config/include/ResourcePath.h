#pragma once

#include <filesystem>
#include <string>

/**
 * @brief Wrapper for a path rooted at the build directory (if supported).
 *        Note that this class should only be used for test purposes.
 */
class ResourcePath {
  public:
    explicit ResourcePath(const std::filesystem::path& path,
                          const std::filesystem::path& prefix = default_resource_prefix);

    std::filesystem::path& path();
    const std::filesystem::path& path() const;

  public:
    static const std::filesystem::path default_resource_prefix;

  private:
    std::filesystem::path path_;
};

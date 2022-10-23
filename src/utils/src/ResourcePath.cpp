#include "ResourcePath.h"

// compile time definition set by cmake
// if set we use it as prefix in order to get absolute paths
#ifdef RESOURCE_PATH_PREFIX
const std::filesystem::path ResourcePath::default_resource_prefix = RESOURCE_PATH_PREFIX;
#else
const std::filesystem::path ResourcePath::default_resource_prefix = std::filesystem::path("");
#endif

ResourcePath::ResourcePath(const std::filesystem::path& path,
                           const std::filesystem::path& prefix)
        : path_(prefix / path) {}

std::filesystem::path& ResourcePath::path()
{
    return path_;
}

const std::filesystem::path& ResourcePath::path() const
{
    return path_;
}

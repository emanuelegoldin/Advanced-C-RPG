#ifndef RESOURCE_LOADER_H
#define RESOURCE_LOADER_H

#include <string>
#include <filesystem>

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

#endif
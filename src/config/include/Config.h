#pragma once

#include <initializer_list>
#include <string_view>
#include <stdexcept>
#include <filesystem>
#include <optional>

#include <toml++/toml.h>

namespace config {
class Config {
public:
    using ConfigPath = std::initializer_list<std::string_view>;

public:
    Config();
    explicit Config(const std::filesystem::path& config_file_path);
    explicit Config(const std::string_view& content);
    Config(const Config& other) = default;
    Config(Config&& other) = default;

    Config& operator=(const Config& other) = default;
    Config& operator=(Config&& other) = default;

    template <typename T>
    T value(const ConfigPath& path) const;

    template <typename T>
    T valueOrDefault(const ConfigPath& path, const T& default_value) const;

    template <typename T>
    T operator[](const ConfigPath& path) const;

    template <typename T>
    void set(const ConfigPath& path, T&& value);

private:
    template <typename T>
    std::optional<T> lookup(const ConfigPath& path) const;

    toml::node_view<const toml::node> resolvePath(const ConfigPath& path) const;

    static std::string toTomlPath(const ConfigPath& path);

private:
    toml::table table_;
};
}

inline config::Config::Config() {}

inline config::Config::Config(const std::filesystem::path& config_file_path)
    : table_(toml::parse_file(config_file_path.string())) {}

inline config::Config::Config(const std::string_view& content)
    : table_(toml::parse(content)) {}

template <typename T>
T config::Config::value(const ConfigPath& path) const {
    auto optional_value = lookup<T>(path);
    
    if (!optional_value.has_value()) {
        throw std::invalid_argument("Unable to lookup path " + toTomlPath(path));
    }

    return optional_value.value();
}

template <typename T>
T config::Config::valueOrDefault(const ConfigPath& path, const T& default_value) const {
    auto optional_value = lookup<T>(path);
    return optional_value.value_or(default_value);
}

template <typename T>
T config::Config::operator[](const ConfigPath& path) const {
    return value<T>(path);
}

template <typename T>
void config::Config::set(const ConfigPath& path, T&& value) {
    table_.insert_or_assign(toTomlPath(path), value);
}

template <typename T>
std::optional<T> config::Config::lookup(const ConfigPath& path) const {
    const auto view = resolvePath(path);
    return view.value<T>();
}

inline toml::node_view<const toml::node> config::Config::resolvePath(const ConfigPath& path) const {
    return table_.at_path(toTomlPath(path));
}

inline std::string config::Config::toTomlPath(const ConfigPath& path) {
    std::string toml_path;

    for (auto it = path.begin(); it != path.end(); ++it) {
        if (it != path.begin()) {
            toml_path.append(".");
        }
        toml_path.append(*it);
    }

    return toml_path;
}

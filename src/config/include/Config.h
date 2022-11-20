#pragma once

#include <array>
#include <filesystem>
#include <initializer_list>
#include <optional>
#include <stdexcept>
#include <string_view>

#include <SFML/Graphics.hpp>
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

    template <typename T> T value(const ConfigPath& path) const;
    template <typename T> T valueOrDefault(const ConfigPath& path, const T& default_value) const;

    template <typename T, size_t size> std::array<T, size> arrayValue(const ConfigPath& path) const;
    template <typename T, size_t size>
    std::array<T, size> arrayValueOrDefault(const ConfigPath& path,
                                            const std::array<T, size>& default_value) const;

    template <typename T> void set(const ConfigPath& path, T&& value);

  private:
    template <typename T> std::optional<T> lookup(const ConfigPath& path) const;

    toml::node_view<const toml::node> resolvePath(const ConfigPath& path) const;

    static std::string toTomlPath(const ConfigPath& path);

  private:
    toml::table table_;
};
} // namespace config

inline config::Config::Config() {}

inline config::Config::Config(const std::filesystem::path& config_file_path)
    : table_(toml::parse_file(config_file_path.string())) {}

inline config::Config::Config(const std::string_view& content) : table_(toml::parse(content)) {}

template <typename T> T config::Config::value(const ConfigPath& path) const {
    auto optional_value = lookup<T>(path);

    if (!optional_value.has_value()) {
        throw std::invalid_argument("Unable to lookup path " + toTomlPath(path));
    }

    return optional_value.value();
}

template <> inline sf::IntRect config::Config::value(const ConfigPath& path) const {
    std::array<int64_t, 4> data = arrayValue<int64_t, 4>(path);
    return sf::IntRect(data[0], data[1], data[2], data[3]);
}

template <typename T>
T config::Config::valueOrDefault(const ConfigPath& path, const T& default_value) const {
    auto optional_value = lookup<T>(path);
    return optional_value.value_or(default_value);
}

template <>
inline sf::IntRect config::Config::valueOrDefault(const ConfigPath& path,
                                                  const sf::IntRect& default_value) const {
    std::array<int64_t, 4> default_array{ default_value.left, default_value.top,
                                          default_value.width, default_value.height };
    std::array<int64_t, 4> data = arrayValueOrDefault<int64_t, 4>(path, default_array);
    return sf::IntRect(data[0], data[1], data[2], data[3]);
}

template <typename T, size_t size>
std::array<T, size> config::Config::arrayValue(const ConfigPath& path) const {
    auto node = resolvePath(path);
    const toml::array* arr = node.as_array();
    std::array<T, size> result;

    if (arr->size() != result.size()) {
        throw std::invalid_argument("Path '" + toTomlPath(path) + "' doesn't contain " +
                                    std::to_string(size) + " values");
    }

    for (size_t i = 0; i < arr->size(); ++i) {
        result[i] = arr->at(i).as<T>()->get();
    }

    return result;
}

template <typename T, size_t size>
std::array<T, size>
config::Config::arrayValueOrDefault(const ConfigPath& path,
                                    const std::array<T, size>& default_value) const {
    auto node = resolvePath(path);
    const toml::array* arr = node.as_array();

    if (arr == nullptr || arr->size() != size) {
        return default_value;
    } else {
        std::array<T, size> result;

        for (size_t i = 0; i < arr->size(); ++i) {
            result[i] = arr->at(i).as<T>()->get();
        }

        return result;
    }
}

template <typename T> void config::Config::set(const ConfigPath& path, T&& value) {
    table_.insert_or_assign(toTomlPath(path), value);
}

template <typename T> std::optional<T> config::Config::lookup(const ConfigPath& path) const {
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

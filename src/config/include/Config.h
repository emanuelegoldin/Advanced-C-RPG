#pragma once

#include <array>
#include <filesystem>
#include <initializer_list>
#include <optional>
#include <stdexcept>
#include <string_view>

#include <SFML/Graphics.hpp>
#include <toml++/toml.h>

#include "ConfigTable.h"

namespace config {
/**
 * @brief Abstraction for reading a configuration file and offering simple access to members.
 *        Use ConfigTable if iteration or therelike is required.
 */
class Config {
  public:
    Config();
    explicit Config(const std::filesystem::path& config_file_path);
    explicit Config(const std::string_view& content);
    Config(const Config& other);
    Config(Config&& other);

    Config& operator=(const Config& other);
    Config& operator=(Config&& other);

    template <typename T> T value(const ConfigPath& path) const;
    template <typename T> T valueOrDefault(const ConfigPath& path, const T& default_value) const;

    template <typename T, size_t size> std::array<T, size> arrayValue(const ConfigPath& path) const;
    template <typename T, size_t size>
    std::array<T, size> arrayValueOrDefault(const ConfigPath& path,
                                            const std::array<T, size>& default_value) const;

    template <typename T> void set(const ConfigPath& path, T&& value);

    std::optional<const ConfigTable> table(const ConfigPath& path) const;
    std::optional<ConfigTable> table(const ConfigPath& path);

    const std::vector<ConfigTable> arrayOfTables(const ConfigPath& path) const;
    std::vector<ConfigTable> arrayOfTables(const ConfigPath& path);

    friend std::ostream& operator<<(std::ostream& os, const config::Config& config) {
        return (os << config.table_);
    }

  private:
    toml::table table_;
    ConfigTable root_;
};
} // namespace config

inline config::Config::Config() : table_{}, root_(table_) {}

inline config::Config::Config(const std::filesystem::path& config_file_path)
    : table_(toml::parse_file(config_file_path.string())), root_(table_) {}

inline config::Config::Config(const std::string_view& content)
    : table_(toml::parse(content)), root_(table_) {}

inline config::Config::Config(const Config& other) : table_(other.table_), root_(table_) {}

inline config::Config::Config(Config&& other) : table_(std::move(other.table_)), root_(table_) {}

inline config::Config& config::Config::operator=(const Config& other) {
    table_ = other.table_;
    root_ = ConfigTable(table_);
    return *this;
}

inline config::Config& config::Config::operator=(Config&& other) {
    table_ = std::move(other.table_);
    root_ = ConfigTable(table_);
    return *this;
}

template <typename T> inline T config::Config::value(const ConfigPath& path) const {
    return root_.value<T>(path);
}

template <typename T>
inline T config::Config::valueOrDefault(const ConfigPath& path, const T& default_value) const {
    return root_.valueOrDefault(path, default_value);
}

template <typename T, size_t size>
inline std::array<T, size> config::Config::arrayValue(const ConfigPath& path) const {
    return root_.template arrayValue<T, size>(path);
}

template <typename T, size_t size>
std::array<T, size> inline config::Config::arrayValueOrDefault(
    const ConfigPath& path, const std::array<T, size>& default_value) const {
    return root_.arrayValueOrDefault(path, default_value);
}

template <typename T> inline void config::Config::set(const ConfigPath& path, T&& value) {
    root_.set(path, std::forward(value));
}

inline std::optional<const config::ConfigTable>
config::Config::table(const ConfigPath& path) const {
    return root_.table(path);
}

inline std::optional<config::ConfigTable> config::Config::table(const ConfigPath& path) {
    return root_.table(path);
}

inline const std::vector<config::ConfigTable>
config::Config::arrayOfTables(const ConfigPath& path) const {
    return root_.arrayOfTables(path);
}

inline std::vector<config::ConfigTable> config::Config::arrayOfTables(const ConfigPath& path) {
    return root_.arrayOfTables(path);
}

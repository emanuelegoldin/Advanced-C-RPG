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

/**
 * @brief Abstraction for a configuration path. Usage: { "root", "subconfig", "othertable", "key" }.
 */
using ConfigPath = std::initializer_list<std::string_view>;

/**
 * @brief Abstraction for table like configuration. In TOML everything starting with '[]'
 *        is a table and can be converted to a ConfigTable.
 *        Should be used in combination with Config and shouldn't be created directly.
 */
class ConfigTable {
  public:
    template <class T> class Iterator {
      public:
        Iterator(T& source);
        Iterator(T& source, toml::table_iterator it);

        Iterator operator++();
        Iterator operator++(int);
        Iterator operator--();
        Iterator operator--(int);

        bool operator==(const Iterator& other) const;

        auto operator*() const;

        bool isTable() const;
        std::string_view key() const;

        std::optional<ConfigTable> table() const;

        template <class V> V value() const;
        template <class V> V valueOrDefault(V&& default_value) const;

      private:
        T& source_;
        toml::table_iterator it_;
    };

    using const_iterator = Iterator<const ConfigTable>;
    using iterator = Iterator<ConfigTable>;

  public:
    explicit ConfigTable(toml::table& source);
    ConfigTable(const ConfigTable& other);
    ConfigTable(ConfigTable&& other);

    ConfigTable& operator=(const ConfigTable& other);
    ConfigTable& operator=(ConfigTable&& other);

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

    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;

  private:
    template <typename T> std::optional<T> lookup(const ConfigPath& path) const;
    toml::node_view<toml::node> resolvePath(const ConfigPath& path) const;
    std::vector<ConfigTable> internalArrayOfTables(const ConfigPath& path) const;
    static std::string toTomlPath(const ConfigPath& path);

  private:
    toml::table& source_;
};
} // namespace config

inline config::ConfigTable::ConfigTable(toml::table& source) : source_(source) {}

inline config::ConfigTable::ConfigTable(const ConfigTable& other) : source_(other.source_) {}

inline config::ConfigTable::ConfigTable(ConfigTable&& other) : source_(other.source_) {}

inline config::ConfigTable& config::ConfigTable::operator=(const ConfigTable& other) {
    source_ = other.source_;
    return *this;
}

inline config::ConfigTable& config::ConfigTable::operator=(ConfigTable&& other) {
    source_ = other.source_;
    return *this;
}

template <typename T> T config::ConfigTable::value(const ConfigPath& path) const {
    auto optional_value = lookup<T>(path);

    if (!optional_value.has_value()) {
        throw std::invalid_argument("Unable to lookup path " + toTomlPath(path));
    }

    return optional_value.value();
}

template <> inline sf::IntRect config::ConfigTable::value(const ConfigPath& path) const {
    std::array<int64_t, 4> data = arrayValue<int64_t, 4>(path);
    return sf::IntRect(data[0], data[1], data[2], data[3]);
}

template <> inline sf::Vector2f config::ConfigTable::value(const ConfigPath& path) const {
    std::array<float, 2> data{ arrayValue<float, 2>(path) };
    return sf::Vector2f{ data[0], data[1] };
}

template <typename T>
T config::ConfigTable::valueOrDefault(const ConfigPath& path, const T& default_value) const {
    auto optional_value = lookup<T>(path);
    return optional_value.value_or(default_value);
}

template <>
inline sf::IntRect config::ConfigTable::valueOrDefault(const ConfigPath& path,
                                                       const sf::IntRect& default_value) const {
    std::array<int64_t, 4> default_array{ default_value.left, default_value.top,
                                          default_value.width, default_value.height };
    std::array<int64_t, 4> data = arrayValueOrDefault<int64_t, 4>(path, default_array);
    return sf::IntRect(data[0], data[1], data[2], data[3]);
}

template <>
inline sf::Vector2f config::ConfigTable::valueOrDefault(const ConfigPath& path,
                                                        const sf::Vector2f& default_value) const {
    std::array<float, 2> default_array{ default_value.x, default_value.y };
    std::array<float, 2> data{ arrayValueOrDefault<float, 2>(path, default_array) };
    return sf::Vector2f{ data[0], data[1] };
}

template <typename T, size_t size>
std::array<T, size> config::ConfigTable::arrayValue(const ConfigPath& path) const {
    auto node = resolvePath(path);
    const toml::array* arr = node.as_array();
    std::array<T, size> result;

    if (arr == nullptr || arr->size() != result.size()) {
        throw std::invalid_argument("Path '" + toTomlPath(path) + "' doesn't contain " +
                                    std::to_string(size) + " values");
    }

    for (size_t i = 0; i < arr->size(); ++i) {
        std::optional<T> value = arr->at(i).value<T>();
        if (value.has_value()) {
            result[i] = value.value();
        }
    }

    return result;
}

template <typename T, size_t size>
std::array<T, size>
config::ConfigTable::arrayValueOrDefault(const ConfigPath& path,
                                         const std::array<T, size>& default_value) const {
    auto node = resolvePath(path);
    const toml::array* arr = node.as_array();

    if (arr == nullptr || arr->size() != size) {
        return default_value;
    } else {
        std::array<T, size> result;

        for (size_t i = 0; i < arr->size(); ++i) {
            std::optional<T> value = arr->at(i).value<T>();
            if (value.has_value()) {
                result[i] = value.value();
            }
        }

        return result;
    }
}

template <typename T> void config::ConfigTable::set(const ConfigPath& path, T&& value) {
    source_.insert_or_assign(toTomlPath(path), value);
}

inline std::optional<const config::ConfigTable>
config::ConfigTable::table(const ConfigPath& path) const {
    if (path.size() == 0) {
        return *this;
    }

    toml::table* sub_table = source_[toTomlPath(path)].as_table();
    return (sub_table == nullptr) ? std::nullopt : std::make_optional(ConfigTable{ *sub_table });
}

inline std::optional<config::ConfigTable> config::ConfigTable::table(const ConfigPath& path) {
    const ConfigTable* const_this = this;
    return const_this->table(path);
}

inline const std::vector<config::ConfigTable>
config::ConfigTable::arrayOfTables(const ConfigPath& path) const {
    return internalArrayOfTables(path);
}

inline std::vector<config::ConfigTable> config::ConfigTable::arrayOfTables(const ConfigPath& path) {
    return internalArrayOfTables(path);
}

inline config::ConfigTable::iterator config::ConfigTable::begin() {
    return iterator(*this);
}

inline config::ConfigTable::iterator config::ConfigTable::end() {
    return iterator(*this, source_.end());
}

inline config::ConfigTable::const_iterator config::ConfigTable::begin() const {
    return const_iterator(*this);
}

inline config::ConfigTable::const_iterator config::ConfigTable::end() const {
    return const_iterator(*this, source_.end());
}

template <typename T> std::optional<T> config::ConfigTable::lookup(const ConfigPath& path) const {
    const auto view = resolvePath(path);
    return view.value<T>();
}

inline toml::node_view<toml::node> config::ConfigTable::resolvePath(const ConfigPath& path) const {
    return source_.at_path(toTomlPath(path));
}

inline std::string config::ConfigTable::toTomlPath(const ConfigPath& path) {
    std::string toml_path;

    for (auto it = path.begin(); it != path.end(); ++it) {
        if (it != path.begin()) {
            toml_path.append(".");
        }
        toml_path.append(*it);
    }

    return toml_path;
}

inline std::vector<config::ConfigTable>
config::ConfigTable::internalArrayOfTables(const ConfigPath& path) const {
    if (path.size() == 0) {
        return { *this };
    }

    std::vector<ConfigTable> tables;
    toml::array* array_of_tables = source_[toTomlPath(path)].as_array();
    for (auto it = array_of_tables->begin(); it != array_of_tables->end(); ++it) {
        if (it->is_table()) {
            tables.emplace_back(*(it->as_table()));
        }
    }

    return tables;
}

template <class T>
config::ConfigTable::Iterator<T>::Iterator(T& source)
    : source_(source), it_(source.source_.begin()) {}

template <class T>
config::ConfigTable::Iterator<T>::Iterator(T& source, toml::table_iterator it)
    : source_(source), it_(it) {}

template <class T> config::ConfigTable::Iterator<T> config::ConfigTable::Iterator<T>::operator++() {
    ++it_;
    return *this;
}

template <class T>
config::ConfigTable::Iterator<T> config::ConfigTable::Iterator<T>::operator++(int) {
    return Iterator<T>(source_, it_++);
}

template <class T> config::ConfigTable::Iterator<T> config::ConfigTable::Iterator<T>::operator--() {
    --it_;
    return *this;
}

template <class T>
config::ConfigTable::Iterator<T> config::ConfigTable::Iterator<T>::operator--(int) {
    return Iterator<T>(source_, it_--);
}

template <class T>
bool config::ConfigTable::Iterator<T>::operator==(const Iterator<T>& other) const {
    return it_ == other.it_ && &source_ == &other.source_;
}

template <class T> auto config::ConfigTable::Iterator<T>::operator*() const {
    return *it_;
}

template <class T> bool config::ConfigTable::Iterator<T>::isTable() const {
    auto [key, value] = *it_;
    return value.is_table();
}

template <class T> std::string_view config::ConfigTable::Iterator<T>::key() const {
    auto [key, value] = *it_;
    return key.str();
}

template <class T>
std::optional<config::ConfigTable> config::ConfigTable::Iterator<T>::table() const {
    auto [key, value] = *it_;
    return isTable() ? source_.table({ key.str() }) : std::nullopt;
}

template <class T> template <class V> V config::ConfigTable::Iterator<T>::value() const {
    auto [key, value] = *it_;
    V* converted_value = value.as<V>();

    if (converted_value == nullptr) {
        std::string key_name{ key.str() };
        std::string target_type{ typeid(V).name() };
        throw std::invalid_argument("Can't convert value of '" + key_name + "' to " + target_type);
    }

    return *converted_value;
}

template <class T>
template <class V>
V config::ConfigTable::Iterator<T>::valueOrDefault(V&& default_value) const {
    auto [key, value] = *it_;
    V* converted_value = value.as<V>();

    if (converted_value == nullptr) {
        return default_value;
    }

    return *converted_value;
}

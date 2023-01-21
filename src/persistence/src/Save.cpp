#include "Save.h"

#include "Config.h"

Save::Save(const std::filesystem::path& save_path) : save_path_{ save_path } {}

bool Save::exists() const {
    using std::filesystem::directory_iterator;
    using std::filesystem::is_directory;

    return is_directory(save_path_) &&
           std::distance(directory_iterator{ save_path_ }, directory_iterator{}) > 0;
}

const std::filesystem::path& Save::path() const {
    return save_path_;
}

void Save::save(const Saveable& saveable, const std::string& filename) const {
    if (!exists()) {
        std::filesystem::create_directories(save_path_);
    }

    const std::filesystem::path path = save_path_ / filename;

    config::Config config;
    std::optional<config::ConfigTable> table{ config.table({}) };

    if (table.has_value()) {
        saveable.saveTo(table.value());
        std::ofstream out{ path };
        out << config;
    }
}

void Save::load(Saveable& target, const std::string& filename) const {
    const std::filesystem::path path = save_path_ / filename;
    config::Config config{ path };
    std::optional<config::ConfigTable> table{ config.table({}) };

    if (table.has_value()) {
        target.loadFrom(table.value());
    }
}

#include "Save.h"

#include "Config.h"

Save::Save(const std::filesystem::path& save_path) : save_path_{ save_path } {
    std::filesystem::create_directories(save_path_);
}

void Save::save(const Saveable& saveable, const std::string& filename) const {
    const std::filesystem::path path = save_path_ / filename;
    config::Config config;
    saveable.saveTo(config);

    std::ofstream out{ path };
    out << config;
}

void Save::load(const Saveable& target, const std::string& filename) const {
    const std::filesystem::path path = save_path_ / filename;
    config::Config config{ path };
    target.loadFrom(config);
}

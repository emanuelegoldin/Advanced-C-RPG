#include "GameConfig.h"

#include <filesystem>
#include <stdexcept>
#include <cstdint>

GameConfig::GameConfig(const std::string& filename) : root_config_{filename} {
    initializeWindowConfig();
    loadAdditionalConfig(state_config_key);
    loadAdditionalConfig(entity_config_key);
}

const GameWindowConfig& GameConfig::windowConfig() const {
    return window_config_;
}

const resource::Config& GameConfig::entityConfig(const std::string& entity_name) const {
    const auto& entity_config = entityConfig();
    if (!entity_config.contains(entity_name)) {
        throw std::invalid_argument("Unable to find config for entity '" + entity_name + "'");
    }

    return entity_config.at(entity_name);
}

const resource::Config& GameConfig::stateConfig(const std::string& state_name) const {
    const auto& state_config = stateConfig();
    if (!state_config.contains(state_name)) {
        throw std::invalid_argument("Unable to find config for state '" + state_name + "'");
    }

    return state_config.at(state_name);
}

const std::unordered_map<std::string, resource::Config>& GameConfig::entityConfig() const {
    return sub_config_.at(entity_config_key);
}

const std::unordered_map<std::string, resource::Config>& GameConfig::stateConfig() const {
    return sub_config_.at(state_config_key);
}

void GameConfig::initializeWindowConfig() {
    window_config_.width = root_config_.valueOrDefault({"window", "width"}, 800);
    window_config_.height = root_config_.valueOrDefault({"window", "height"}, 600);
    window_config_.frame_rate_limit = root_config_.valueOrDefault({"window", "frame_rate_limit"}, 140);
    window_config_.v_sync_enabled = root_config_.valueOrDefault({"window", "v_sync_enabled"}, false);
    window_config_.title = root_config_.valueOrDefault({"window", "title"}, std::string{"RPG"});
}

void GameConfig::loadAdditionalConfig(const std::string& key) {
    const std::filesystem::path config_path{root_config_.value<std::string>({"config", key})};

    if (sub_config_.contains(key)) {
        throw std::logic_error("Config directory '" + key + "' is already loaded");
    }

    sub_config_[key] = {};
    for (const auto& entry : std::filesystem::directory_iterator{config_path}) {
        if (entry.is_regular_file()) {
            const std::filesystem::path entry_path = entry.path();
            std::string filename = entry_path.filename();
            
            if (filename.ends_with(toml_file_suffix)) {
                size_t suffix_size = toml_file_suffix.length();
                filename.erase(filename.size() - suffix_size);

                sub_config_[key][filename] = resource::Config(entry_path);
            }
        }
    }
}

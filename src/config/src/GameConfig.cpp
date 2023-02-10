#include "GameConfig.h"

#include <cstdint>
#include <filesystem>
#include <stdexcept>

namespace config {
GameConfig::GameConfig() {}

GameConfig::GameConfig(const std::string_view& content) : root_config_{ content } {
    initialize();
}

GameConfig::GameConfig(const std::filesystem::path& file_path)
    : root_path_{ file_path.parent_path().parent_path() }, root_config_{ file_path } {
    initialize();
}

const GameWindowConfig& GameConfig::windowConfig() const {
    return window_config_;
}

const Config& GameConfig::entityConfig(const std::string& entity_name) const {
    const auto& entity_config = entityConfig();
    if (entity_config.find(entity_name) == entity_config.end()) {
        throw std::invalid_argument("Unable to find config for entity '" + entity_name + "'");
    }

    return entity_config.at(entity_name);
}

const Config& GameConfig::stateConfig(const std::string& state_name) const {
    const auto& state_config = stateConfig();
    if (state_config.find(state_name) == state_config.end()) {
        throw std::invalid_argument("Unable to find config for state '" + state_name + "'");
    }

    return state_config.at(state_name);
}

const Config& GameConfig::mapConfig(const std::string& map_name) const {
    const auto& map_config = mapConfig();
    if (map_config.find(map_name) == map_config.end()) {
        throw std::invalid_argument("Unable to find config for map '" + map_name + "'");
    }

    return map_config.at(map_name);
}

const Config& GameConfig::itemConfig(const std::string& items) const {
    const auto& item_config = itemConfig();
    if (item_config.find(items) == item_config.end()) {
        throw std::invalid_argument("Unable to find config for item '" + items + "'");
    }

    return item_config.at(items);
}

const Config& GameConfig::audioConfig(const std::string& audio_name) const {
    const auto& audio_config = audioConfig();
    if (audio_config.find(audio_name) == audio_config.end()) {
        throw std::invalid_argument("Unable to find config for audio '" + audio_name + "'");
    }

    return audio_config.at(audio_name);
}

const Config& GameConfig::guiConfig(const std::string& gui) const {
    const auto& gui_config = guiConfig();
    if (gui_config.find(gui) == gui_config.end()) {
        throw std::invalid_argument("Unable to find config for gui component '" + gui + "'");
    }

    return gui_config.at(gui);
}

const std::unordered_map<std::string, Config>& GameConfig::entityConfig() const {
    return sub_config_.at(entity_config_key);
}

const std::unordered_map<std::string, Config>& GameConfig::stateConfig() const {
    return sub_config_.at(state_config_key);
}

const std::unordered_map<std::string, Config>& GameConfig::mapConfig() const {
    return sub_config_.at(map_config_key);
}

const std::unordered_map<std::string, Config>& GameConfig::itemConfig() const {
    return sub_config_.at(item_config_key);
}

const std::unordered_map<std::string, Config>& GameConfig::audioConfig() const {
    return sub_config_.at(audio_config_key);
}

const std::unordered_map<std::string, Config>& GameConfig::guiConfig() const {
    return sub_config_.at(gui_config_key);
}

GameWindowConfig& GameConfig::windowConfig() {
    return window_config_;
}

std::unordered_map<std::string, Config>& GameConfig::entityConfig() {
    return sub_config_.at(entity_config_key);
}

std::unordered_map<std::string, Config>& GameConfig::stateConfig() {
    return sub_config_.at(state_config_key);
}

std::unordered_map<std::string, Config>& GameConfig::itemConfig() {
    return sub_config_.at(item_config_key);
}

std::unordered_map<std::string, Config>& GameConfig::audioConfig() {
    return sub_config_.at(audio_config_key);
}

std::unordered_map<std::string, Config>& GameConfig::guiConfig() {
    return sub_config_.at(gui_config_key);
}

const std::filesystem::path& GameConfig::rootPath() const {
    return root_path_;
}

std::unordered_map<std::string, std::unordered_map<std::string, Config>>&
GameConfig::internalConfig() {
    return sub_config_;
}

void GameConfig::initialize() {
    initializeWindowConfig();
    loadAdditionalConfig(state_config_key);
    loadAdditionalConfig(entity_config_key);
    loadAdditionalConfig(map_config_key);
    loadAdditionalConfig(item_config_key);
    loadAdditionalConfig(audio_config_key);
    loadAdditionalConfig(gui_config_key);
}

void GameConfig::initializeWindowConfig() {
    window_config_.width = root_config_.valueOrDefault({ "window", "width" }, 800);
    window_config_.height = root_config_.valueOrDefault({ "window", "height" }, 600);
    window_config_.frame_rate_limit =
        root_config_.valueOrDefault({ "window", "frame_rate_limit" }, 140);
    window_config_.v_sync_enabled =
        root_config_.valueOrDefault({ "window", "v_sync_enabled" }, false);
    window_config_.title = root_config_.valueOrDefault({ "window", "title" }, std::string{ "RPG" });
}

void GameConfig::loadAdditionalConfig(const std::string& key) {
    const std::filesystem::path relative_config_path{ root_config_.value<std::string>(
        { "config", key }) };
    const std::filesystem::path config_path{ root_path_ / relative_config_path };

    if (sub_config_.find(key) != sub_config_.end()) {
        throw std::logic_error("Config directory '" + key + "' is already loaded");
    }

    sub_config_[key] = {};
    for (const auto& entry : std::filesystem::directory_iterator{ config_path }) {
        if (entry.is_regular_file()) {
            const std::filesystem::path entry_path = entry.path();
            std::string filename = entry_path.filename().string();

            if (filename.rfind(toml_file_suffix) == filename.length() - toml_file_suffix.length()) {
                size_t suffix_size = toml_file_suffix.length();
                filename.erase(filename.size() - suffix_size);

                sub_config_[key][filename] = Config(entry_path);
            }
        }
    }
}
} // namespace config

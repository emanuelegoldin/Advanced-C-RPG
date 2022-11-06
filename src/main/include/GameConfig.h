#pragma once

#include <string>
#include <filesystem>
#include <unordered_map>
#include <array>

#include "Config.h"

struct GameWindowConfig {
    size_t width;
    size_t height;
    size_t frame_rate_limit;
    bool v_sync_enabled;
    std::string title;
};

class GameConfig {
public:
    GameConfig(const std::string& filename);

    const GameWindowConfig& windowConfig() const;
    const resource::Config& entityConfig(const std::string& entity_name) const;
    const resource::Config& stateConfig(const std::string& state_name) const;

    const std::unordered_map<std::string, resource::Config>& entityConfig() const;
    const std::unordered_map<std::string, resource::Config>& stateConfig() const;

private:
    void initializeWindowConfig();
    void loadAdditionalConfig(const std::string& key);

private:
    static inline const std::string state_config_key{"state_config_dir"};
    static inline const std::string entity_config_key{"entity_config_dir"};
    static inline const std::string toml_file_suffix{".toml"};

private:
    const resource::Config root_config_;
    std::unordered_map<std::string, std::unordered_map<std::string, resource::Config>> sub_config_;
    GameWindowConfig window_config_;
};

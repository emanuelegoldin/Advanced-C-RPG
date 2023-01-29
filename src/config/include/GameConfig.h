#pragma once

#include <array>
#include <filesystem>
#include <string>
#include <string_view>
#include <unordered_map>

#include "Config.h"

namespace config {

struct GameWindowConfig {
    size_t width{ 800 };
    size_t height{ 600 };
    size_t frame_rate_limit{ 60 };
    bool v_sync_enabled{ false };
    std::string title{ "RPG" };
};

class GameConfig {
  public:
    GameConfig();
    explicit GameConfig(const std::filesystem::path& file_path);
    explicit GameConfig(const std::string_view& content);

    const GameWindowConfig& windowConfig() const;
    const Config& entityConfig(const std::string& entity_name) const;
    const Config& stateConfig(const std::string& state_name) const;
    const Config& mapConfig(const std::string& map_name) const;
    const Config& itemConfig(const std::string& items) const;
    const Config& audioConfig(const std::string& audio_name) const;
    const Config& guiConfig(const std::string& gui) const;
    const std::unordered_map<std::string, Config>& entityConfig() const;
    const std::unordered_map<std::string, Config>& stateConfig() const;
    const std::unordered_map<std::string, Config>& mapConfig() const;
    const std::unordered_map<std::string, Config>& itemConfig() const;
    const std::unordered_map<std::string, Config>& audioConfig() const;
    const std::unordered_map<std::string, Config>& guiConfig() const;

    GameWindowConfig& windowConfig();
    std::unordered_map<std::string, Config>& entityConfig();
    std::unordered_map<std::string, Config>& stateConfig();
    std::unordered_map<std::string, Config>& itemConfig();
    std::unordered_map<std::string, Config>& audioConfig();
    std::unordered_map<std::string, Config>& guiConfig();

    const std::filesystem::path& rootPath() const;

    std::unordered_map<std::string, std::unordered_map<std::string, Config>>& internalConfig();

  public:
    static inline const std::string state_config_key{ "state_config_dir" };
    static inline const std::string entity_config_key{ "entity_config_dir" };
    static inline const std::string map_config_key{ "map_config_dir" };
    static inline const std::string item_config_key{ "item_config_dir" };
    static inline const std::string audio_config_key{ "audio_config_dir" };
    static inline const std::string gui_config_key{ "gui_config_dir" };
    static inline const std::string toml_file_suffix{ ".toml" };

  private:
    void initialize();
    void initializeWindowConfig();
    void loadAdditionalConfig(const std::string& key);

  private:
    const std::filesystem::path root_path_;
    const Config root_config_;
    std::unordered_map<std::string, std::unordered_map<std::string, Config>> sub_config_;
    GameWindowConfig window_config_;
};
} // namespace config

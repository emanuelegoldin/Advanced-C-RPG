#pragma once

#include <filesystem>
#include <memory>
#include <unordered_map>

#include <SFML/Graphics.hpp>

#include "Config.h"

/**
 * @brief Loads font and texture resources and caches them as much as possible.
 *        This class guarantees pointer stability - e.g. the pointer to a ressource
 *        will always stay the same.
 */
class ResourceLoader {
  public:
    explicit ResourceLoader(const std::filesystem::path& root_path);

    /**
     * @brief Get the Texture object. If the Texture object already exists a
     *        const reference to the existing object will get returned.
     *        Note that the area parameter only has an effect when loading the
     *        texture the first time since it defines which part of the texture
     *        is usable.
     *        In general it is recommended to load the whole texture (e.g. don't pass an area)
     *        and limit the displayed texture via sf::Sprite's functions.
     */
    const sf::Texture& getTexture(const std::string& texture_path,
                                  const sf::IntRect& area = sf::IntRect()) const;
    const sf::Font& getFont(const std::string& font_path) const;

    const sf::Font& getFont(const config::Config& config, const config::ConfigPath& key) const;

  private:
    const std::filesystem::path root_path_;
    mutable std::unordered_map<std::string, std::unique_ptr<sf::Texture>> textures_;
    mutable std::unordered_map<std::string, std::unique_ptr<sf::Font>> fonts_;
};

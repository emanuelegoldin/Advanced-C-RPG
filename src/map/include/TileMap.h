#ifndef TILEMAP_H
#define TILEMAP_H

#include <filesystem>
#include <vector>

#include "SFML/Graphics.hpp"

#include "Map.h"
#include "TileSet.h"

class TileMap : public sf::Transformable {
  public:
    explicit TileMap(sf::Vector2u worldGridSize, sf::Vector2u viewGridSize);

    bool load(const TileSet& tileSet, const Layer& layer,
              const std::filesystem::path& tileset_path);
    void render(sf::RenderTarget &target, sf::Vector2i viewGridPosition) const;

  private:
//    sf::VertexArray vertices;
    std::unique_ptr<std::vector<sf::VertexArray>> mapTilesVertices;
    sf::Vector2u mapTilesDimension;
    sf::Texture texture;
    sf::Vector2u worldGridSize;
    sf::Vector2u viewGridSize;

};

#endif

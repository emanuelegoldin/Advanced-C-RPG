#pragma once

#include <filesystem>
#include <vector>

#include "SFML/Graphics.hpp"

#include "Map.h"
#include "TileSet.h"

class TileMap : public sf::Transformable {
  public:
    TileMap(sf::Vector2u worldGridSize, sf::Vector2u viewGridSize);

    bool isOpenGateLayer() const;
    bool load(const TileSet& tileSet, const Layer& layer,
              const std::filesystem::path& tileset_path);
    void render(sf::RenderTarget& target, sf::Vector2i viewGridPosition) const;

  private:
    bool openGateLayer = false;

    std::vector<sf::VertexArray> mapTilesVertices;
    sf::Vector2u mapTilesDimensions;
    sf::Vector2u mapTileGridSize;
    sf::Texture texture;

    std::vector<unsigned int>
    calculateMapTileRenderIndices(const sf::Vector2i& viewGridPosition) const;
};
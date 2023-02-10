#include "TileMap.h"

#include <algorithm>
#include <cmath>

TileMap::TileMap(sf::Vector2u worldGridSize, sf::Vector2u viewGridSize) {
    sf::Vector2f worldGridSizeF = { static_cast<float>(worldGridSize.x),
                                    static_cast<float>(worldGridSize.y) };
    mapTileGridSize = { viewGridSize.x + 2, viewGridSize.y + 2 };
    mapTilesDimensions = {
        static_cast<unsigned>(std::ceil(worldGridSizeF.x / static_cast<float>(mapTileGridSize.x))),
        static_cast<unsigned>(std::ceil(worldGridSizeF.y / static_cast<float>(mapTileGridSize.y)))
    };
    mapTilesVertices.resize(size_t(mapTilesDimensions.x) * mapTilesDimensions.y,
                            sf::VertexArray(sf::Quads, size_t(mapTileGridSize.x) * mapTileGridSize.y * 4));
}

bool TileMap::load(const TileSet& tileSet, const Layer& layer,
                   const std::filesystem::path& tileset_path) {
    openGateLayer = layer.getName() == "OpenGate" || layer.getName() == "OpenGateTop";

    auto tileSetSourcePath = tileset_path / tileSet.getImage();
    texture.loadFromFile(tileSetSourcePath.string());

    const std::vector<int>& data = layer.getData();

    for (size_t i = 0; i < data.size(); i++) {
        if (data[i] != 0) {
            size_t columns = tileSet.getColumns();
            size_t val = size_t(data[i]) - tileSet.getFirstGid();

            sf::Vector2<size_t> texCoords = { val % columns,
                                              static_cast<unsigned long>(floor(val / columns)) };
            sf::Vector2<size_t> tilePosition = {
                i % layer.getWidth(), static_cast<unsigned long>(floor(i / layer.getWidth()))
            };

            size_t mapTileIndex = tilePosition.x / mapTileGridSize.x +
                                  tilePosition.y / mapTileGridSize.y * mapTilesDimensions.x;
            size_t mapTileTileIndex = tilePosition.x % mapTileGridSize.x +
                                      tilePosition.y % mapTileGridSize.y * mapTileGridSize.x;

            sf::Vertex* quad = &mapTilesVertices[mapTileIndex][mapTileTileIndex * 4];

            auto xPos1 = static_cast<float>(tilePosition.x * tileSet.getTileWidth());
            auto xPos2 = static_cast<float>((tilePosition.x + 1) * tileSet.getTileWidth());
            auto yPos1 = static_cast<float>(tilePosition.y * tileSet.getTileHeight());
            auto yPos2 = static_cast<float>((tilePosition.y + 1) * tileSet.getTileHeight());

            auto x1 = static_cast<float>(texCoords.x * tileSet.getTileWidth());
            auto x2 = static_cast<float>((texCoords.x + 1) * tileSet.getTileWidth());
            auto y1 = static_cast<float>(texCoords.y * tileSet.getTileHeight());
            auto y2 = static_cast<float>((texCoords.y + 1) * tileSet.getTileHeight());

            // define its 4 corners
            quad[0].position = sf::Vector2f(xPos1, yPos1);
            quad[1].position = sf::Vector2f(xPos2, yPos1);
            quad[2].position = sf::Vector2f(xPos2, yPos2);
            quad[3].position = sf::Vector2f(xPos1, yPos2);

            // define its 4 texture coordinates
            quad[0].texCoords = sf::Vector2f(x1, y1);
            quad[1].texCoords = sf::Vector2f(x2, y1);
            quad[2].texCoords = sf::Vector2f(x2, y2);
            quad[3].texCoords = sf::Vector2f(x1, y2);
        }
    }
    return true;
}

bool TileMap::isOpenGateLayer() const {
    return openGateLayer;
}

void TileMap::render(sf::RenderTarget& target, sf::Vector2i viewGridPosition) const {
    sf::RenderStates states = sf::RenderStates::Default;
    states.transform *= getTransform();
    states.texture = &texture;

    std::vector<unsigned> mapTileRenderIndices = calculateMapTileRenderIndices(viewGridPosition);

    for (unsigned i : mapTileRenderIndices) {
        target.draw(mapTilesVertices[i], states);
    }
}

std::vector<unsigned>
TileMap::calculateMapTileRenderIndices(const sf::Vector2i& viewGridPosition) const {
    sf::Vector2u mapTileCoords = { viewGridPosition.x / mapTileGridSize.x,
                                   viewGridPosition.y / mapTileGridSize.y };

    unsigned mapTileIndex = mapTileCoords.x + mapTileCoords.y * mapTilesDimensions.x;
    sf::Vector2i mapTileOffset = {
        viewGridPosition.x % mapTileGridSize.x > mapTileGridSize.x / 2 ? 1 : -1,
        viewGridPosition.y % mapTileGridSize.y > mapTileGridSize.y / 2 ? 1 : -1
    };

    std::vector<unsigned> mapTileRenderIndices = { mapTileIndex };
    if (mapTileOffset.x == 1 && mapTileCoords.x < mapTilesDimensions.x) {
        mapTileRenderIndices.emplace_back(mapTileIndex + 1);
    } else if (mapTileOffset.x == -1 && mapTileCoords.x > 0) {
        mapTileRenderIndices.emplace_back(mapTileIndex - 1);
    }
    if (mapTileOffset.y == 1 && mapTileCoords.y < mapTilesDimensions.y) {
        mapTileRenderIndices.emplace_back(mapTileIndex + mapTilesDimensions.x);
    } else if (mapTileOffset.y == -1 && mapTileCoords.y > 0) {
        mapTileRenderIndices.emplace_back(mapTileIndex - mapTilesDimensions.x);
    }
    if (mapTileRenderIndices.size() == 3) {
        mapTileRenderIndices.emplace_back(mapTileRenderIndices[1] + mapTileRenderIndices[2] -
                                          mapTileIndex);
    }
    return mapTileRenderIndices;
}

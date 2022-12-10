#include "TileMap.h"

#include <algorithm>
#include <cmath>
#include <iostream>

TileMap::TileMap(sf::Vector2u worldGridSize, sf::Vector2u viewGridSize)
    : worldGridSize(worldGridSize), viewGridSize(viewGridSize) {}

bool TileMap::load(const TileSet& tileSet, const Layer& layer,
                   const std::filesystem::path& tileset_path) {
    auto tileSetSourcePath = tileset_path / tileSet.getImage();
    texture.loadFromFile(tileSetSourcePath.string());

    sf::Vector2f worldGridSizeF = { static_cast<float>(worldGridSize.x),
                                    static_cast<float>(worldGridSize.y) };
    sf::Vector2f viewGridSizeF = { static_cast<float>(viewGridSize.x),
                                   static_cast<float>(viewGridSize.y) };
    sf::Vector2u mapTilesDimension = {
        static_cast<unsigned>(std::ceil(worldGridSizeF.x / viewGridSizeF.x)),
        static_cast<unsigned>(std::ceil(worldGridSizeF.y / viewGridSizeF.y))
    };
    mapTilesVertices.resize(mapTilesDimension.x * mapTilesDimension.y,
                            sf::VertexArray(sf::Quads, viewGridSize.x * viewGridSize.y * 4));
    std::cout << viewGridSize.x << " " << viewGridSize.y << std::endl;
    std::cout << mapTilesDimension.x << " " << mapTilesDimension.y << std::endl;

    std::vector<int> data = layer.getData();

    for (size_t i = 0; i < data.size(); i++) {
        if (data[i] != 0) {
            size_t columns = tileSet.getColumns();
            size_t val = data[i] - tileSet.getFirstGid();

            size_t x = val % columns;
            size_t y = floor(val / columns);

            size_t xPos = i % layer.getWidth();
            size_t yPos = floor(i / layer.getWidth());

            unsigned mapTileIndex =
                xPos / viewGridSize.x + yPos / viewGridSize.y * mapTilesDimension.y;
            if (i != 0 && i % layer.getWidth() == 0) {
                std::cout << std::endl;
            }
            std::cout << mapTileIndex;

            sf::Vertex* quad = &mapTilesVertices[mapTileIndex][(xPos + yPos * viewGridSize.y) * 4];

            auto xPos1 = static_cast<float>(xPos * tileSet.getTileWidth());
            auto xPos2 = static_cast<float>((xPos + 1) * tileSet.getTileWidth());
            auto yPos1 = static_cast<float>(yPos * tileSet.getTileHeight());
            auto yPos2 = static_cast<float>((yPos + 1) * tileSet.getTileHeight());

            auto x1 = static_cast<float>(x * tileSet.getTileWidth());
            auto x2 = static_cast<float>((x + 1) * tileSet.getTileWidth());
            auto y1 = static_cast<float>(y * tileSet.getTileHeight());
            auto y2 = static_cast<float>((y + 1) * tileSet.getTileHeight());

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

void TileMap::render(sf::RenderTarget& target, [[maybe_unused]]sf::Vector2i viewGridPosition) const {
    sf::RenderStates states = sf::RenderStates::Default;
    states.transform *= getTransform();
    states.texture = &texture;
//    sf::Vector2i from = {
//        std::max(0, viewGridPosition.x - static_cast<int>(std::floor(viewGridSize.x / 2)) - 1),
//        std::max(0, viewGridPosition.y - static_cast<int>(std::floor(viewGridSize.y / 2)) - 1)
//    };
//    sf::Vector2i to = {
//        std::min(static_cast<int>(worldGridSize.x),
//                 viewGridPosition.x + static_cast<int>(std::ceil(viewGridSize.x / 2)) + 2),
//        std::min(static_cast<int>(worldGridSize.y),
//                 viewGridPosition.y + static_cast<int>(std::ceil(viewGridSize.y / 2)) + 2)
//    };
//
//    sf::VertexArray renderVertices;
//    renderVertices.setPrimitiveType(sf::Quads);
//    renderVertices.resize((to.x - from.x + to.y - from.y) * 4);
//
//    for (int x = from.x; x < to.x; x++) {
//        for (int y = from.y; y < to.y; y++) {
//            for (int i = 0; i < 4; i++) {
//                renderVertices.append(vertices[(x + y * worldGridSize.x) * 4 + i]);
//            }
//        }
//    }
//    target.draw(renderVertices, states);
    for (const sf::VertexArray& vertices : mapTilesVertices) {
        target.draw(vertices, states);
    }
}

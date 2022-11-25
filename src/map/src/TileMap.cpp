#include "TileMap.h"
#include "ResourcePath.h"

#include <cmath>
#include <algorithm>
#include <iostream>

TileMap::TileMap(sf::Vector2u worldGridSize, sf::Vector2u viewGridSize)
        : worldGridSize(worldGridSize), viewGridSize(viewGridSize) {

}

bool TileMap::load(const TileSet &tileSet, const Layer &layer) {
    const ResourcePath tileSetSourcePath("assets/tilesets/" + tileSet.getImage());
    texture.loadFromFile(tileSetSourcePath.path().string());

    vertices.setPrimitiveType(sf::Quads);
    vertices.resize(layer.getWidth() * layer.getHeight() * 4);

    std::vector<int> data = layer.getData();

    for (size_t i = 0; i < data.size(); i++) {
        if (data[i] != 0) {
            size_t columns = tileSet.getColumns();
            size_t val = data[i] - tileSet.getFirstGid();

            size_t y = floor(val / columns);
            size_t x = val % columns;

            size_t yPos = floor(i / layer.getWidth());
            size_t xPos = i % layer.getWidth();

            sf::Vertex *quad = &vertices[i * 4];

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

void TileMap::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    states.transform *= getTransform();
    states.texture = &texture;
    target.draw(vertices, states);
}

void TileMap::render(sf::RenderTarget &target, sf::Vector2i viewGridPosition) const {
    sf::RenderStates states = sf::RenderStates::Default;
    states.transform *= getTransform();
    states.texture = &texture;
    sf::Vector2i from = {std::max(0, viewGridPosition.x - static_cast<int>(viewGridSize.x / 4)),
                         std::max(0, viewGridPosition.y - static_cast<int>(viewGridSize.y / 4))};
    sf::Vector2i to = {std::min(static_cast<int>(worldGridSize.x), viewGridPosition.x + static_cast<int>(viewGridSize.x / 4)),
                       std::min(static_cast<int>(worldGridSize.y), viewGridPosition.y + static_cast<int>(viewGridSize.y / 4))};
    std::cout << from.x << "-" << to.x << " | " << from.y << "-" << to.y << std::endl;
    sf::VertexArray renderVertices;

    renderVertices.resize(to.x - from.x + to.y - from.y * 4);
    for (int x = from.x; x < to.x; x++) {
        for (int y = from.y; y < to.y; y++) {
            for (int i = 0; i < 4; i++) {
                renderVertices.append(vertices[x + y * worldGridSize.x + i]);
            }
        }
    }
//    for (int i = 0; i < 4; i++) {
//        std::cout << renderVertices[i].position.x << " " << renderVertices[i].position.y << " - "
//            << renderVertices[i].texCoords.x << " " << renderVertices[i].texCoords.y << std::endl;
//    }
    target.draw(renderVertices, states);
}


#ifndef TILESET_H
#define TILESET_H

#include "rapidjson/document.h"

#include <string>

class TileSet {
  private:
    int firstGid;
    int columns;
    std::string image;
    int imageHeight;
    int imageWidth;
    int margin;
    std::string name;
    int spacing;
    int tileCount;
    std::string tiledVersion;
    int tileHeight;
    int tileWidth;
    std::string type;
    float version;

  public:
    TileSet() = default;
    TileSet(int firstGid, const std::string& tileSetJson);

    [[nodiscard]] int getFirstGid() const { return firstGid; }
    [[nodiscard]] int getColumns() const { return columns; }
    [[nodiscard]] const std::string& getImage() const { return image; }
    [[nodiscard]] int getImageHeight() const { return imageHeight; }
    [[nodiscard]] int getImageWidth() const { return imageWidth; }
    [[nodiscard]] int getMargin() const { return margin; }
    [[nodiscard]] const std::string& getName() const { return name; }
    [[nodiscard]] int getSpacing() const { return spacing; }
    [[nodiscard]] int getTileCount() const { return tileCount; }
    [[nodiscard]] const std::string& getTiledVersion() const { return tiledVersion; }
    [[nodiscard]] int getTileHeight() const { return tileHeight; }
    [[nodiscard]] int getTileWidth() const { return tileWidth; }
    [[nodiscard]] const std::string& getType() const { return type; }
};
#endif

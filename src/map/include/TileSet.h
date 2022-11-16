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
    TileSet(int firstGid, const std::string& tileSet);

    int getFirstGid() const { return firstGid; }
    int getColumns() const { return columns; }
    const std::string& getImage() const { return image; }
    int getImageHeight() const { return imageHeight; }
    int getImageWidth() const { return imageWidth; }
    int getMargin() const { return margin; }
    const std::string& getName() const { return name; }
    int getSpacing() const { return spacing; }
    int getTileCount() const { return tileCount; }
    const std::string& getTiledVersion() const { return tiledVersion; }
    int getTileHeight() const { return tileHeight; }
    int getTileWidth() const { return tileWidth; }
    const std::string& getType() const { return type; }
};
#endif

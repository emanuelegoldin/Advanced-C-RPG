#ifndef TILESETMAP_H
#define TILESETMAP_H

#include "rapidjson/document.h"

#include <string>

class TileSetMap {
  private:
    int firstgid;
    std::string source;

  public:
    TileSetMap(const rapidjson::Value& value) {
        firstgid = value["firstgid"].GetInt();
        source = value["source"].GetString();
    }

    int getFirstGId() { return firstgid; }
    const std::string& getSource() { return source; }
};

#endif

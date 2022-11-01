#ifndef RPG_TILESETMAP_H
#define RPG_TILESETMAP_H

#include "rapidjson/document.h"

#include <string>

class TileSetMap {
private:
    int firstgid;
    std::string source;

public:
    TileSetMap(rapidjson::Value& value) {
        firstgid = value["firstgid"].GetInt();
        source = value["source"].GetString();
    }

    ~TileSetMap() {}

    int getFirstGId() { return firstgid; }
    std::string getSource() { return source; }
};

#endif

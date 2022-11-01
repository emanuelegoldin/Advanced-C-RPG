#ifndef RPG_LAYER_H
#define RPG_LAYER_H

#include "rapidjson/document.h"

#include <vector>

class Layer {
private:
    std::vector<int> data;
    int height;
    int id;
    std::string image;
    std::string name;
    int opacity;
    std::string type;
    bool visible;
    int width;
    int x;
    int y;

public:
    Layer(){};
    Layer(rapidjson::Value& value);
    ~Layer();

    std::vector<int> getData() { return data; }
    int getHeight() { return height; }
    int getId() { return id; }
    std::string getImage() { return image; }
    std::string getName() { return name; }
    int getOpacity() { return opacity; }
    std::string getType() { return type; }
    bool isVisible() { return visible; }
    int getWidth() { return width; }
    int getX() { return x; }
    int getY() { return y; }
};

#endif

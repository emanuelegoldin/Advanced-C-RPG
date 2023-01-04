#ifndef LAYER_H
#define LAYER_H

#include "LayerObject.h"
#include "rapidjson/document.h"

#include <vector>

class Layer {
  private:
    std::vector<int> data;
    int height;
    int id;
    std::string image;
    std::string name;
    std::vector<LayerObject> layerObjects;
    int opacity;
    std::string type;
    bool visible;
    int width;
    int x;
    int y;

  public:
    Layer() = default;
    Layer(const rapidjson::Value& value);

    const std::vector<int>& getData() const { return data; }
    int getHeight() const { return height; }
    int getId() const { return id; }
    const std::string& getImage() const { return image; }
    const std::string& getName() const { return name; }
    const std::vector<LayerObject>& getLayerObjects() const { return layerObjects; }
    int getOpacity() const { return opacity; }
    const std::string& getType() const { return type; }
    bool isVisible() const { return visible; }
    int getWidth() const { return width; }
    int getX() const { return x; }
    int getY() const { return y; }
};

#endif

#ifndef LAYEROBJECT_H
#define LAYEROBJECT_H

#include "rapidjson/document.h"

class LayerObject {
  private:
    std::string objectClass;
    int height;
    int id;
    std::string name;
    bool point;
    int rotation;
    bool visible;
    int width;
    float x;
    float y;

  public:
    LayerObject(const rapidjson::Value& value);

    const std::string& getObjectClass() const { return objectClass; };
    int getHeight() const { return height; };
    int getId() const { return id; };
    const std::string& getName() const { return name; };
    bool isPoint() const { return point; };
    int getRotation() const { return rotation; };
    bool isVisible() const { return visible; };
    int getWidth() const { return width; };
    float getX() const { return x; };
    float getY() const { return y; };
};

#endif

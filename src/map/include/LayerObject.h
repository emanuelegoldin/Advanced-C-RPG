#ifndef LAYEROBJECT_H
#define LAYEROBJECT_H

#include <SFML/Graphics.hpp>
#include "rapidjson/document.h"

class LayerObject {
  private:
    std::string objectClass;
    int height;
    int id;
    int itemId;
    std::string name;
    bool point;
    int rotation;
    bool visible;
    int width;
    float x;
    float y;

  public:
    LayerObject(const rapidjson::Value& value);

    [[nodiscard]] const std::string& getObjectClass() const { return objectClass; };
    [[nodiscard]] int getHeight() const { return height; };
    [[nodiscard]] int getId() const { return id; };
    [[nodiscard]] int getItemId() const { return itemId; };
    [[nodiscard]] const std::string& getName() const { return name; };
    [[nodiscard]] bool isPoint() const { return point; };
    [[nodiscard]] int getRotation() const { return rotation; };
    [[nodiscard]] bool isVisible() const { return visible; };
    [[nodiscard]] int getWidth() const { return width; };
    [[nodiscard]] float getX() const { return x; };
    [[nodiscard]] float getY() const { return y; };

    [[nodiscard]] sf::FloatRect getBounds() const;
};

#endif

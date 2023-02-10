#pragma once

#include "rapidjson/document.h"
#include <SFML/Graphics.hpp>
#include <optional>

#include <iostream>
class LayerObject {
  private:
    std::string objectClass;
    int height;
    int id;
    int specifier;
    std::optional<int> quest_id_;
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
    [[nodiscard]] int getId() const { std::cout << id << std::endl; return id; };
    [[nodiscard]] int getSpecifierId() const { return specifier; };
    [[nodiscard]] std::optional<int> getQuestId() const { return quest_id_; };
    [[nodiscard]] const std::string& getName() const { return name; };
    [[nodiscard]] bool isPoint() const { return point; };
    [[nodiscard]] int getRotation() const { return rotation; };
    [[nodiscard]] bool isVisible() const { return visible; };
    [[nodiscard]] int getWidth() const { return width; };
    [[nodiscard]] float getX() const { return x; };
    [[nodiscard]] float getY() const { return y; };

    [[nodiscard]] sf::FloatRect getBounds() const;
};

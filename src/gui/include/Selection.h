#ifndef SELECTION_H
#define SELECTION_H

#include <SFML/Graphics.hpp>
#include <iostream>
template<class T>
class Selection{
    private:
        sf::RectangleShape background{0.0, 0.0};
        std::vector<T> items;
        int rows = 0;
        int columns = 0;
        int capacity = 0;
        int size = 0;
        float MAX_ITEM_WIDTH = 0.0;
        float MAX_ITEM_HEIGHT = 0.0;

    public:
        // Here size represent the window size
        Selection(sf::Vector2f size, int rows, int columns)
                // Scale background
            :   background({size.x * 0.9f, size.y * 0.25f}),
                rows(rows),
                columns(columns),
                capacity(rows * columns),
                // Scale MAX_WIDTH and MAX_HEIGHT
                MAX_ITEM_WIDTH(size.x * 0.9f / columns),
                MAX_ITEM_HEIGHT(size.y * 0.25f / rows){
                    this->background.setFillColor(sf::Color::Green);
                    this-> background.move(size.x * 0.05f, size.y * 0.75f);
                };

        ~Selection(){};

        void render(sf::RenderTarget& target){
            target.draw(this->background);
            for (auto&& item : this->items){
                target.draw(item);
            }
        };

        void addItem(T& item){
            if (this->size < this->capacity){
                this->size++;
                // Place item
                sf::FloatRect r = item.getGlobalBounds();
                item.setPosition(this->background.getPosition());
                item.move(
                    this->MAX_ITEM_WIDTH * (0.5f + (this->size - 1) % this->columns) - r.width / 2.f,
                    this->MAX_ITEM_HEIGHT * (0.5f + (this->size - 1) / this->columns) - r.height / 2.f
                );
                this->items.push_back(std::move(item));
            } else {
                throw std::length_error("Object is full.");
            };
        };
        
        int getSize(){return this->size;};
};

#endif
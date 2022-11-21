#ifndef SELECTION_H
#define SELECTION_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include "UiComponent.h"

template<class T>
class Selection :
    public UiComponent
{
    private:
        sf::RectangleShape background;
        sf::CircleShape cursor;
        std::pair<int,int> cursorPosition = {0, 0};
        std::vector<T> items;
        int rows = 0;
        int columns = 0;
        int capacity = 0;
        int size = 0;
        float CELL_WIDTH = 0.0;
        float CELL_HEIGHT = 0.0;

    public:
        // Here size represent the window size
        Selection(sf::Vector2f size, int rows, int columns)
                // Scale background
            :   background({size.x * .9f, size.y * .25f}),
                cursor((size.y / rows)*.25f*.25f, 3),
                rows(rows),
                columns(columns),
                capacity(rows * columns),
                // Scale MAX_WIDTH and MAX_HEIGHT
                CELL_WIDTH(size.x * 0.9f / columns),
                CELL_HEIGHT(size.y * 0.25f / rows)
                {
                    this->background.setFillColor(sf::Color(110,186,116));
                    this->background.setOutlineColor(sf::Color::Black);
                    this->background.setOutlineThickness(5);
                    this->background.move(size.x * 0.05f, size.y * 0.75f);

                    this->cursor.rotate(90.f);
                    this->cursor.setPosition(
                        this->background.getPosition().x + this->CELL_WIDTH * .20f,
                        this->background.getPosition().y + this->CELL_HEIGHT * .5f - this->cursor.getGlobalBounds().height * .5f
                    );
                };

        ~Selection(){};

        void render(sf::RenderTarget& target) override{
            target.draw(this->background);
            for (auto&& item : this->items){
                target.draw(item);
            }
            target.draw(this->cursor);
        };

        void addItem(T&& item){
            if (this->size < this->capacity){
                this->size++;
                this->items.push_back(std::move(item));
                this->placeItem();
            } else {
                throw std::length_error("Object is full.");
            };
        };

        void placeItem(){
            sf::FloatRect r = this->items.back().getGlobalBounds();
            this->items.back().setPosition(this->background.getPosition());
            this->items.back().move(
                this->CELL_WIDTH * (0.5f + (this->size - 1) % this->columns) - r.width / 2.f,
                this->CELL_HEIGHT * (0.5f + (this->size - 1) / this->columns) - r.height / 2.f
            );
        }
        
        int getSize(){return this->size;};

        void moveCursorLeft(){
            if (this->cursorPosition.second > 0){
                this->cursor.move(
                    -this->CELL_WIDTH,
                    0.f
                );
                this->cursorPosition.second--;
            }
        };

        void moveCursorRight(){
            if (this->cursorPosition.second < this->columns - 1){
                this->cursor.move(
                    this->CELL_WIDTH,
                    0.f
                );
                this->cursorPosition.second++;
            }
        };

        void moveCursorUp(){
            if (this->cursorPosition.first > 0){
                this->cursor.move(
                    0.f,
                    -this->CELL_HEIGHT
                );
                this->cursorPosition.first--;
            }
        };

        void moveCursorDown(){
            if (this->cursorPosition.first < this->rows - 1){
                this->cursor.move(
                    0.f,
                    this->CELL_HEIGHT
                );
                this->cursorPosition.first++;
            }
        };

        int getCurrentSelectedItem(){
            return this->cursorPosition.second + (this->columns * this->cursorPosition.first);
        }

        bool isActive() override {
            return false;
        }

        void update(const sf::Vector2f mousePosView) override {
            (void) mousePosView;
        }
};

#endif
#pragma once

#include <iostream>
#include <cstdint>

#include <SFML/Graphics.hpp>

#include "UiComponent.h"

template <class T>
concept Renderable = requires(T a) {
    std::same_as<sf::Drawable, T>;
};

template <class T>
concept Movable = requires(T a) {
    a.move({});
    a.setPosition({});
};

template <typename ItemType>
requires Movable<ItemType> && Renderable<ItemType>
class CombatMenu : public UiComponent {
  public:
    bool execute_secret_combo_ = false;

  private:
    sf::RectangleShape background_;
    sf::CircleShape cursor_;
    std::pair<int, int> cursorPosition_ = { 0, 0 };
    std::vector<ItemType> items_;
    int rows_ = 0;
    int columns_ = 0;
    int capacity_ = 0;
    int size_ = 0;
    float CELL_WIDTH = 0.0;
    float CELL_HEIGHT = 0.0;
    float rotation_;
    float cursor_radius_scale_;
    uint32_t point_count_;
    sf::Vector2f background_scale_;
    sf::Vector2f cursor_scale_;
    bool show_on_screen_ = false;

    bool handleOtherKeys(const sf::Event::KeyEvent& event) {
        static uint32_t key_sequence_index = 0;
        constexpr std::array<sf::Keyboard::Key, 10> key_sequence{
            sf::Keyboard::Up,   sf::Keyboard::Up,    sf::Keyboard::Down, sf::Keyboard::Down,
            sf::Keyboard::Left, sf::Keyboard::Right, sf::Keyboard::Left, sf::Keyboard::Right,
            sf::Keyboard::B,    sf::Keyboard::A
        };

        if (event.code == key_sequence[key_sequence_index]) {
            if (++key_sequence_index == key_sequence.size()) {
                key_sequence_index = 0;
                return true;
            }
        } else {
            key_sequence_index = 0;
        }

        return false;
    }

    void scaleCells() {
        CELL_WIDTH = background_.getSize().x / columns_;
        CELL_HEIGHT = background_.getSize().y / rows_;
    }

    void scaleCursor() {
        cursor_.setRadius((background_.getSize().y / rows_) * .25f);
        setCursorPosition();
    }

    void setCursorPosition() {
        cursor_.setPosition(background_.getPosition().x + CELL_WIDTH * .20f,
                            background_.getPosition().y + CELL_HEIGHT * .5f -
                                cursor_.getGlobalBounds().height * .5f);
    }

  public:
    // Here size represent the window size
    CombatMenu(sf::Vector2f size, [[maybe_unused]] const config::Config& initialValues)
        // Scale background
        : background_({ size.x * .9f, size.y * .25f }),
          cursor_(), rows_{ initialValues.value<int>({ "configuration", "rows" }) }, columns_{
              initialValues.value<int>({ "configuration", "cols" })
          } {
        background_.setOutlineColor(sf::Color::Black);
        background_.setOutlineThickness(
            initialValues.value<float>({ "configuration", "outline_thickness" }));
        background_.move(size.x * 0.05f, size.y * 0.73f);

        cursor_.setPointCount(3);
        cursor_.rotate(90.f);
        capacity_ = rows_ * columns_;
        scaleCells();
        scaleCursor();
    }

    ~CombatMenu(){};

    void render(sf::RenderTarget& target) override {
        target.draw(background_);
        for (auto& item : items_) {
            target.draw(item);
        }
        target.draw(cursor_);
    }

    void addItem(ItemType&& item) {
        if (size_ < capacity_) {
            size_++;
            items_.push_back(std::move(item));
            placeItem();
        } else {
            throw std::length_error("Object is full.");
        };
    }

    void placeItem() {
        sf::FloatRect r = items_.back().getGlobalBounds();
        items_.back().setPosition(background_.getPosition());
        items_.back().move(CELL_WIDTH * (0.5f + (size_ - 1) % columns_) - r.width / 2.f,
                           CELL_HEIGHT * (0.5f + (size_ - 1) / columns_) - r.height / 2.f);
    }

    int getSize() { return size_; };

    void moveCursorLeft() {
        if (cursorPosition_.second > 0) {
            cursor_.move(-CELL_WIDTH, 0.f);
            cursorPosition_.second--;
        }
    }

    void moveCursorRight() {
        if (cursorPosition_.second < columns_ - 1) {
            cursor_.move(CELL_WIDTH, 0.f);
            cursorPosition_.second++;
        }
    }

    void moveCursorUp() {
        if (cursorPosition_.first > 0) {
            cursor_.move(0.f, -CELL_HEIGHT);
            cursorPosition_.first--;
        }
    }

    void moveCursorDown() {
        if (cursorPosition_.first < rows_ - 1) {
            cursor_.move(0.f, CELL_HEIGHT);
            cursorPosition_.first++;
        }
    }

    int getCurrentSelectedItem() {
        return cursorPosition_.second + (columns_ * cursorPosition_.first);
    }

    bool isActive() const override { return show_on_screen_; }

    void resetState() override {}

    void update([[maybe_unused]] const sf::Vector2f mousePosView,
                [[maybe_unused]] const sf::Vector2i mousePosWindow) override {}

    virtual void handleEvent(const sf::Event& event) override {
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::A) {
                moveCursorLeft();
            } else if (event.key.code == sf::Keyboard::D) {
                moveCursorRight();
            } else if (event.key.code == sf::Keyboard::Enter) {
                show_on_screen_ = false;
            }
            if (handleOtherKeys(event.key)) {
                execute_secret_combo_ = true;
                show_on_screen_ = false;
            }
        }
    }

    void setShow() { show_on_screen_ = true; }

    void setTexture(const sf::Texture& texture) { background_.setTexture(&texture); }
};
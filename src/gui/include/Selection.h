#pragma once

#include "UiComponent.h"
#include <SFML/Graphics.hpp>
#include <iostream>

using enum Player::CombatAction;

template <typename ItemType> class Selection : public UiComponent {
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
    bool show_on_screen_ = false;
    Player::CombatAction selcected_action_ = Player::CombatAction::None;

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
    Selection(sf::Vector2f size)
        // Scale background
        : background_({ size.x * .9f, size.y * .25f }), cursor_() {
        background_.setFillColor(sf::Color(110, 186, 116));
        background_.setOutlineColor(sf::Color::Black);
        background_.setOutlineThickness(5);
        background_.move(size.x * 0.05f, size.y * 0.75f);

        cursor_.setPointCount(3);
        cursor_.rotate(90.f);
    };

    ~Selection(){};

    void render(sf::RenderTarget& target) override {
        target.draw(background_);
        for (auto& item : items_) {
            target.draw(item);
        }
        target.draw(this->cursor_);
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

    bool isActive() override { return show_on_screen_; }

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
                selcected_action_ = getCurrentSelectedItem() == 0 ? Player::CombatAction::Fight
                                                                  : Player::CombatAction::Run;
                show_on_screen_ = false;
            }
            if (handleOtherKeys(event.key)) {
                selcected_action_ = Player::CombatAction::None;
                show_on_screen_ = false;
            }
        }
    }

    void setShow() { show_on_screen_ = true; }

    [[nodiscard]] Player::CombatAction& getSelectedAction() { return selcected_action_; }

    [[nodiscard]] Player::CombatAction getSelectedAction() const { return selcected_action_; }

    void setNumberOfElements(const int rows, const int cols) {
        rows_ = rows;
        columns_ = cols;
        capacity_ = rows * cols;
        scaleCells();
        scaleCursor();
    }
};
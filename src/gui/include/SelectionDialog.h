#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <utility>

#include "Config.h"
#include "ResourceLoader.h"

#include "Button.h"
#include "Selection.h"

class SelectionDialog : public UiComponent {
  private:
    static constexpr uint32_t offset_x = 20;
    static constexpr uint32_t offset_y = 20;

    static const inline sf::Vector2f button_size{ 100, 50 };
    static constexpr uint32_t text_size = 25;

    static const inline sf::Vector2f selection_button_offset{ 50, 50 };
    static const inline sf::Vector2f selection_button_size{ 200, 100 };

  public:
    SelectionDialog(const sf::Vector2u window_size, bool create_new_enabled,
                    const config::Config& config, const ResourceLoader& loader);

    virtual void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    virtual void handleEvent(const sf::Event& event) override;

    virtual void render(sf::RenderTarget& target) override;
    virtual bool isActive() const override;
    virtual void resetState() override;

    bool isSelectionCancelled() const;
    bool isCreateNewSelected() const;
    std::optional<size_t> selectionIndex() const;

    void setInfoText(const std::string& text);

    template <class InputIt>
    void setSelectionElements(
        InputIt first, InputIt last,
        std::function<std::string(const decltype(*std::declval<InputIt>())&)> name_function);

  private:
    void configureText();

    void changePage(int32_t page_offset);

    void updatePagination();
    void updatePaginationText();

    void calculatePageLayout();
    void calculatePageCount();

    void createSelectionElements();
    Button createSelectionButton(uint32_t row, uint32_t col, size_t element_index);
    Button createButton(sf::Vector2f position, sf::Vector2f size, const std::string& text);

  private:
    const sf::Vector2u window_size_;
    const bool create_new_enabled_;
    const sf::Font& font_;
    const sf::Texture& base_button_texture_;
    const sf::Texture& hover_button_texture_;
    const sf::Texture& active_button_texture_;

    Button new_button_;
    Button back_button_;
    sf::Text info_text_;

    Button prev_page_;
    Button next_page_;
    sf::Text page_text_;

    std::vector<Button> selections_;
    std::vector<std::string> selection_names_;

    uint32_t page_size_;
    uint32_t page_size_x_;
    uint32_t page_size_y_;
    uint32_t page_count_;
    uint32_t page_index_;

    sf::Vector2f selection_indent_;

    std::optional<size_t> selection_index_;
};

template <class InputIt>
void SelectionDialog::setSelectionElements(
    InputIt first, InputIt last,
    std::function<std::string(const decltype(*std::declval<InputIt>())&)> name_function) {
    selection_names_.clear();
    page_index_ = 0;

    for (InputIt start = first; start != last; ++start) {
        selection_names_.emplace_back(name_function(*start));
    }

    calculatePageCount();
    updatePagination();
}

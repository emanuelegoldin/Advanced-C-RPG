#include "SelectionDialog.h"

#include <algorithm>

#include <fmt/core.h>

SelectionDialog::SelectionDialog(const sf::Vector2u window_size, bool create_new_enabled,
                                 const config::Config& config, const ResourceLoader& loader)
    : window_size_(window_size), create_new_enabled_{ create_new_enabled },
      font_{ loader.getFont(config.value<std::string>({ "font" })) },
      base_button_texture_{ loader.getTexture(config.value<std::string>({ "button_unpressed" })) },
      hover_button_texture_{ loader.getTexture(config.value<std::string>({ "button_hover" })) },
      active_button_texture_{ loader.getTexture(config.value<std::string>({ "button_pressed" })) },
      new_button_{ createButton({ float(window_size.x - (button_size.x + offset_x)), offset_y },
                                button_size, "Create new") },
      back_button_{ createButton({ offset_x, offset_y }, button_size, "Back") },
      info_text_{ "", font_, text_size },
      prev_page_{ createButton({ offset_x, float(window_size.y - (button_size.y + offset_y)) },
                               button_size, "Previous") },
      next_page_{ createButton({ float(window_size.x - (button_size.x + offset_x)),
                                 float(window_size.y - (button_size.y + offset_y)) },
                               button_size, "Next") },
      page_text_{ "", font_, text_size }, selections_{}, selection_names_{}, page_size_{ 0 },
      page_size_x_{ 0 }, page_size_y_{ 0 }, page_count_{ 0 }, page_index_{ 0 },
      selection_indent_{ selection_button_offset }, selection_index_{} {
    configureText();
    calculatePageLayout();
    calculatePageCount();
    updatePagination();
}

void SelectionDialog::render(sf::RenderTarget& target) {
    back_button_.renderSelfAndChildren(target);
    target.draw(info_text_);
    prev_page_.renderSelfAndChildren(target);
    next_page_.renderSelfAndChildren(target);
    target.draw(page_text_);

    for (auto& element : selections_) {
        element.renderSelfAndChildren(target);
    }

    if (create_new_enabled_) {
        new_button_.renderSelfAndChildren(target);
    }
}

void SelectionDialog::update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) {
    back_button_.update(mousePosView, mousePosWindow);
    prev_page_.update(mousePosView, mousePosWindow);
    next_page_.update(mousePosView, mousePosWindow);

    for (auto& element : selections_) {
        element.update(mousePosView, mousePosWindow);
    }

    if (create_new_enabled_) {
        new_button_.update(mousePosView, mousePosWindow);
    }
}

void SelectionDialog::handleEvent(const sf::Event& event) {
    back_button_.handleEvent(event);
    prev_page_.handleEvent(event);
    next_page_.handleEvent(event);

    if (prev_page_.isActive()) {
        changePage(-1);
        prev_page_.resetAfterPress();
    } else if (next_page_.isActive()) {
        changePage(+1);
        next_page_.resetAfterPress();
    }

    // we need the index if an element is selected
    for (size_t i = 0; i < selections_.size(); ++i) {
        auto& element = selections_[i];
        element.handleEvent(event);
        if (element.isActive()) {
            selection_index_.emplace(i + size_t(page_size_) * page_index_);
        }
    }

    if (create_new_enabled_) {
        new_button_.handleEvent(event);
    }
}

bool SelectionDialog::isActive() const {
    return !back_button_.isActive() && !new_button_.isActive() && !selection_index_.has_value();
}

void SelectionDialog::resetState() {
    back_button_.resetState();
    new_button_.resetState();
    prev_page_.resetState();
    next_page_.resetState();

    selection_index_.reset();

    selection_names_.clear();
    calculatePageCount();
    updatePagination();
}

bool SelectionDialog::isSelectionCancelled() const {
    return back_button_.isActive();
}

bool SelectionDialog::isCreateNewSelected() const {
    return new_button_.isActive();
}

std::optional<size_t> SelectionDialog::selectionIndex() const {
    return selection_index_;
}

void SelectionDialog::setInfoText(const std::string& text) {
    info_text_.setString(text);

    sf::FloatRect extent = info_text_.getLocalBounds();
    float text_offset_y = static_cast<float>(button_size.y - extent.height) / 2.0f;
    info_text_.setPosition(
        { float(window_size_.x / 2) - extent.width / 2, offset_y + text_offset_y });
}

void SelectionDialog::configureText() {
    page_text_.setOutlineColor(sf::Color::Black);
    page_text_.setOutlineThickness(2.0f);
    info_text_.setOutlineColor(sf::Color::Black);
    info_text_.setOutlineThickness(2.0f);
}

void SelectionDialog::changePage(int32_t page_offset) {
    int32_t max_page_index = std::max(int32_t(page_count_) - 1, 0);
    uint32_t next_page_index = std::clamp(int32_t(page_index_) + page_offset, 0, max_page_index);

    if (next_page_index != page_index_) {
        page_index_ = next_page_index;
        updatePagination();
    }
}

void SelectionDialog::updatePagination() {
    updatePaginationText();
    createSelectionElements();
}

void SelectionDialog::updatePaginationText() {
    page_text_.setString(fmt::format("Page {} of {}", page_index_, page_count_));

    sf::FloatRect extent = page_text_.getLocalBounds();
    float text_offset_y = static_cast<float>(button_size.y - extent.height) / 2.0f;
    page_text_.setPosition({ float(window_size_.x / 2) - extent.width / 2,
                             window_size_.y - (offset_y + extent.height + text_offset_y) });
}

void SelectionDialog::calculatePageLayout() {
    float vertical_used_space = 2 * (offset_y + button_size.y);
    float layout_offset_y = selection_button_offset.y + vertical_used_space;

    // calculate page size
    page_size_x_ = uint32_t((window_size_.x - selection_button_offset.x) /
                            (selection_button_size.x + selection_button_offset.x));
    page_size_y_ = uint32_t((window_size_.y - layout_offset_y) / (selection_button_size.y +
                            selection_button_offset.y));
    page_size_ = page_size_x_ * page_size_y_;

    // calculate indent in order to center selection content
    sf::Vector2f selection_space{
        selection_button_offset.x * (page_size_x_ - 1) + selection_button_size.x * page_size_x_,
        selection_button_offset.y * (page_size_y_ - 1) + selection_button_size.y * page_size_y_
    };

    selection_indent_.x = (window_size_.x - selection_space.x) / 2.0f;
    selection_indent_.y = (window_size_.y - (selection_space.y + vertical_used_space)) / 2.0f;
}

void SelectionDialog::calculatePageCount() {
    page_count_ = uint32_t((selection_names_.size() + page_size_ - 1) / page_size_);
    page_count_ = (page_count_ == 0) ? 1 : page_count_;
}

void SelectionDialog::createSelectionElements() {
    selections_.clear();
    selections_.reserve(page_size_);

    for (uint32_t row = 0; row < page_size_y_; ++row) {
        for (uint32_t col = 0; col < page_size_x_; ++col) {
            uint32_t index = row * page_size_x_ + col + page_index_ * page_size_;
            if (index >= selection_names_.size()) {
                return;
            }

            selections_.emplace_back(createSelectionButton(row, col, index));
        }
    }
}

Button SelectionDialog::createSelectionButton(uint32_t row, uint32_t col, size_t index) {
    float pos_x =
        col * selection_button_size.x + col * selection_button_offset.x + selection_indent_.x;
    float pos_y = row * selection_button_size.y + row * selection_button_offset.y +
                  (offset_y + button_size.y) + selection_indent_.y;

    return createButton({ pos_x, pos_y }, selection_button_size, selection_names_[index]);
}

Button SelectionDialog::createButton(sf::Vector2f position, sf::Vector2f size,
                                     const std::string& text) {
    auto baseBtnColor = sf::Color::White;
    auto hoverBtnColor = sf::Color::White;
    auto activeBtnColor = sf::Color::White;

    return Button(position, size, text, font_, baseBtnColor, hoverBtnColor, activeBtnColor,
                  base_button_texture_, hover_button_texture_, active_button_texture_);
}

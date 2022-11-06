#include "SelectionItem.h"

SelectionItem::SelectionItem(std::string text, std::function<void()> callback)
    :   text(text),
        callback(callback)
    {}
SelectionItem::~SelectionItem(){}

std::string SelectionItem::getText(){
    return this->text;
}

void SelectionItem::onSelect(){
    std::invoke(this->callback);
}
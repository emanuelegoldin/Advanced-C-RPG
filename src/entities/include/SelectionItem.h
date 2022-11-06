#ifndef SELECTIONITEM_H
#define SELECTIONITEM_H

#include <functional>
#include <string>
#include <vector>

class SelectionItem{
    private:
        std::string text;
        std::function<void()> callback;
    public:
        SelectionItem(std::string text, std::function<void()> callback);
        virtual ~SelectionItem();
        std::string getText();
        void onSelect();
};

#endif
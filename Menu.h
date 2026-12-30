#pragma once
#include "File.h"
#include <map>
#include <string>
#include <stdexcept>
#include <sstream>

struct MenuItem {
    std::string name;
    Order type;
};

class Menu {
private:
    const std::map<int, MenuItem> items = {
        {1, {"По размеру файла", BySize}},
        {2, {"По дате создания", ByDate}},
        {3, {"Без сортировки", Original}}
    };

public:
    void show(std::ostream& output) const {
        output << "Выберите метод сортировки:\n";
        for (const auto& item : items)
            output << item.first << ") " << item.second.name << '\n';
        output << "Номер пункта: ";
    }

    Order getChoice(std::istream& input) const {
        std::string line;
        std::getline(input, line);
        std::istringstream value(line);
        int choice;
        char extra;
        if (!(value >> choice) || (value >> extra) || !items.count(choice))
            throw std::invalid_argument("Такого пункта меню нет");
        return items.at(choice).type;
    }
};

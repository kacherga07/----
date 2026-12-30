#pragma once
#include <algorithm>
#include <string>
#include <vector>
#include <ostream>

// Значения режимов не зависят от цифр в меню.
enum Order { Original, BySize, ByDate };

class File {
private:
    std::string fileName;
    std::string creationDate;
    int size;
    inline static Order sortType = Original;

public:
    File(std::string name, std::string date, int bytes)
        : fileName(name), creationDate(date), size(bytes) {}

    const std::string& getName() const { return fileName; }
    const std::string& getDate() const { return creationDate; }
    int getSize() const { return size; }

    bool operator<(const File& other) const {
        if (sortType == BySize) return size > other.size;
        if (sortType == ByDate) return creationDate < other.creationDate;
        return false;
    }

    static void sortFiles(std::vector<File>& files, Order type) {
        sortType = type;
        if (type != Original) std::sort(files.begin(), files.end());
    }
};

inline void printFiles(const std::vector<File>& files, std::ostream& output) {
    for (const auto& file : files) {
        output << "Имя файла: " << file.getName() << "\t";
        output << "Дата создания: " << file.getDate() << "\t";
        output << "Размер: " << file.getSize() << " байт" << std::endl;
    }
}

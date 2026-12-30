#pragma once
#include "FileParser.h"
#include <fstream>
#include <istream>
#include <ostream>
#include <vector>
#include <string>
#include <stdexcept>

class FileReader {
public:
    // В тестах вместо файла можно передать строковый поток.
    static std::vector<File> read(std::istream& input, std::ostream& errors) {
        std::vector<File> files;
        std::string line;
        int number = 0;
        while (std::getline(input, line)) {
            ++number;
            if (number == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
            try {
                files.push_back(FileParser::createFile(line));
            } catch (const std::invalid_argument& error) {
                errors << "Строка " << number << ". " << error.what() << '\n';
            }
        }
        if (input.bad()) throw std::runtime_error("Ошибка чтения файла");
        if (files.empty()) throw std::runtime_error("Нет корректных записей");
        return files;
    }

    static std::vector<File> load(const std::string& path, std::ostream& errors) {
        std::ifstream input(path);
        if (!input) throw std::runtime_error("Не удалось открыть " + path);
        return read(input, errors);
    }
};

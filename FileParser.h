#pragma once
#include "File.h"
#include "DateValidator.h"
#include <regex>
#include <stdexcept>
#include <string>

class FileParser {
private:
    // Группа 1 содержит поле без окружающих пробелов.
    static std::string takeField(std::string& line, const std::regex& pattern, const std::string& error) {
        std::smatch result;
        if (!std::regex_search(line, result, pattern)) throw std::invalid_argument(error);
        std::string field = result[1].str();
        line.replace(result.position(), result.length(), " ");
        return field;
    }

    static int parseSize(const std::string& value) {
        try {
            return std::stoi(value);
        } catch (const std::out_of_range&) {
            throw std::invalid_argument("Размер не помещается в int");
        }
    }

public:
    static File createFile(std::string line) {
        static const std::regex prefix(R"(^\s*(File|file|Files|files|Файл|файл|Файлы|файлы)\s+)");
        static const std::regex namePattern(R"re((?:^|\s)"([^"]+)"(?=\s|$))re");
        static const std::regex datePattern(R"((?:^|\s)(\d{4}\.\d{2}\.\d{2})(?=\s|$))");
        static const std::regex sizePattern(R"((?:^|\s)(\d+)(?=\s|$))");
        line = std::regex_replace(line, prefix, "");
        std::string name = takeField(line, namePattern, "Нужно имя в кавычках");
        if (name.find_first_not_of(" \t\r\n") == std::string::npos)
            throw std::invalid_argument("Пустое имя");
        std::string date = takeField(line, datePattern, "Нужна дата гггг.мм.дд");
        if (!DateValidator::valid(date)) throw std::invalid_argument("Несуществующая дата");
        std::string bytes = takeField(line, sizePattern, "Нужен целый неотрицательный размер");
        // Повторное поле или мусор остаются в строке.
        if (line.find_first_not_of(" \t\r\n") != std::string::npos)
            throw std::invalid_argument("Лишние данные");
        return File(name, date, parseSize(bytes));
    }
};

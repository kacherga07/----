#pragma once
#include <regex>
#include <string>

class DateValidator {
private:
    static bool leapYear(int year) {
        return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    }

public:
    static bool valid(const std::string& date) {
        static const std::regex pattern(R"(\d{4}\.\d{2}\.\d{2})");
        if (!std::regex_match(date, pattern)) return false;
        int year = std::stoi(date.substr(0, 4));
        int month = std::stoi(date.substr(5, 2));
        int day = std::stoi(date.substr(8, 2));
        if (!year || month < 1 || month > 12) return false;
        int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
        if (leapYear(year)) days[2] = 29;
        return day >= 1 && day <= days[month];
    }
};

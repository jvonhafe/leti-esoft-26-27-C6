#include "../../headers/domain/TestResult.h"
#include <stdexcept>
#include <cctype>

namespace {
bool allDigits(const std::string& s, size_t from, size_t len) {
    if (from + len > s.size()) return false;
    for (size_t i = from; i < from + len; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    return true;
}
}

void TestResult::validateDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-' ||
        !allDigits(date, 0, 4) || !allDigits(date, 5, 2) || !allDigits(date, 8, 2)) {
        throw std::invalid_argument("Analysis date must have the format YYYY-MM-DD.");
    }
    int year = std::stoi(date.substr(0, 4));
    int month = std::stoi(date.substr(5, 2));
    int day = std::stoi(date.substr(8, 2));
    static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) {
        throw std::invalid_argument("Analysis date has an invalid month.");
    }
    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    int maxDay = daysInMonth[month - 1] + ((month == 2 && leap) ? 1 : 0);
    if (day < 1 || day > maxDay) {
        throw std::invalid_argument("Analysis date has an invalid day.");
    }
}

void TestResult::validateTime(const std::string& time) {
    if (time.size() != 5 || time[2] != ':' || !allDigits(time, 0, 2) || !allDigits(time, 3, 2)) {
        throw std::invalid_argument("Analysis time must have the format HH:mm.");
    }
    int hour = std::stoi(time.substr(0, 2));
    int minute = std::stoi(time.substr(3, 2));
    if (hour > 23 || minute > 59) {
        throw std::invalid_argument("Analysis time must be between 00:00 and 23:59.");
    }
}

TestResult::TestResult(const std::string& parameterCode,
                       const std::string& value,
                       const std::string& date,
                       const std::string& time)
    : parameterCode(parameterCode), value(value), date(date), time(time) {
    if (parameterCode.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument("Parameter code cannot be empty.");
    }
    if (value.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument("Test result value cannot be empty.");
    }
    validateDate(date);
    validateTime(time);
}

std::string TestResult::getParameterCode() const { return parameterCode; }
std::string TestResult::getValue() const { return value; }
std::string TestResult::getDate() const { return date; }
std::string TestResult::getTime() const { return time; }

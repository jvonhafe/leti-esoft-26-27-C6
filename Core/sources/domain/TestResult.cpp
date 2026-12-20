#include "../../headers/domain/TestResult.h"
#include <stdexcept>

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
}

std::string TestResult::getParameterCode() const { return parameterCode; }
std::string TestResult::getValue() const { return value; }
std::string TestResult::getDate() const { return date; }
std::string TestResult::getTime() const { return time; }

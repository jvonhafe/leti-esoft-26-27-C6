#ifndef TESTRESULT_H
#define TESTRESULT_H

#include <string>

class TestResult {
private:
    std::string parameterCode;
    std::string value;
    std::string date;
    std::string time;

public:
    TestResult(const std::string& parameterCode,
               const std::string& value,
               const std::string& date,
               const std::string& time);

    static void validateDate(const std::string& date);
    static void validateTime(const std::string& time);

    std::string getParameterCode() const;
    std::string getValue() const;
    std::string getDate() const;
    std::string getTime() const;
};

#endif // TESTRESULT_H

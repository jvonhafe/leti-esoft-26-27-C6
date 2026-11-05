#ifndef TESTTYPE_H
#define TESTTYPE_H

#include <string>
#include <vector>
#include "Parameter.h"

class TestType {
private:
    std::string internalCode;
    std::string nhsCode;
    std::string description;
    std::vector<Parameter> selectedParameters;

    void validateInternalCode(const std::string& code);
    void validateNHSCode(const std::string& code);

public:
    TestType(const std::string& internalCode, const std::string& nhsCode, const std::string& description, const std::vector<Parameter>& parameters);

    std::string getInternalCode() const;
    std::string getNhsCode() const;
    std::string getDescription() const;
    std::vector<Parameter> getParameters() const;
};

#endif // TESTTYPE_H
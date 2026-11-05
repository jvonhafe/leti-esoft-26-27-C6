#include "../../headers/domain/TestType.h"
#include <stdexcept>
#include <cctype>

TestType::TestType(const std::string& internalCode, const std::string& nhsCode, const std::string& description, const std::vector<Parameter>& parameters) 
    : description(description), selectedParameters(parameters) {
    
    validateInternalCode(internalCode);
    validateNHSCode(nhsCode);
    
    this->internalCode = internalCode;
    this->nhsCode = nhsCode;
}

void TestType::validateInternalCode(const std::string& code) {
    if (code.length() != 4) {
        throw std::invalid_argument("Internal Code must have exactly 4 digits.");
    }
    for (char c : code) {
        if (!std::isdigit(c)) {
            throw std::invalid_argument("Internal Code must contain only digits.");
        }
    }
}

void TestType::validateNHSCode(const std::string& code) {
    if (code.length() != 5) {
        throw std::invalid_argument("NHS Code must have exactly 5 alphanumeric characters.");
    }
    for (char c : code) {
        if (!std::isalnum(c)) {
            throw std::invalid_argument("NHS Code must contain only alphanumeric characters.");
        }
    }
}

std::string TestType::getInternalCode() const { return internalCode; }
std::string TestType::getNhsCode() const { return nhsCode; }
std::string TestType::getDescription() const { return description; }
std::vector<Parameter> TestType::getParameters() const { return selectedParameters; }
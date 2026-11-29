#include "../../headers/domain/Test.h"
#include <stdexcept>
#include <cctype>

void Test::validateNhsCode(const std::string& nhsCode) {
    if (nhsCode.length() != 12) {
        throw std::invalid_argument("Test NHS code must have exactly 12 alphanumeric characters.");
    }
    for (char c : nhsCode) {
        if (!std::isalnum(static_cast<unsigned char>(c))) {
            throw std::invalid_argument("Test NHS code must be alphanumeric.");
        }
    }
}

void Test::validateParameters(const std::vector<Parameter>& parameters) {
    if (parameters.empty()) {
        throw std::invalid_argument("At least one parameter must be selected for the test.");
    }
}

void Test::validateParametersBelongToTestType(const std::vector<Parameter>& parameters, const TestType& testType) {
    for (const auto& selected : parameters) {
        bool found = false;
        for (const auto& allowed : testType.getParameters()) {
            if (allowed.getCode() == selected.getCode()) { found = true; break; }
        }
        if (!found) {
            throw std::invalid_argument("Parameter " + selected.getCode() + " does not belong to the selected test type.");
        }
    }
}

Test::Test(const std::string& internalCode,
           const std::string& nhsCode,
           const Client& client,
           const ClinicalAnalysisLaboratory& laboratory,
           const TestType& testType,
           const std::vector<Parameter>& parameters,
           const std::string& registrationDate)
    : internalCode(internalCode),
      nhsCode(nhsCode),
      client(client),
      laboratory(laboratory),
      testType(testType),
      parameters(parameters),
      registrationDate(registrationDate) {
    if (internalCode.empty()) {
        throw std::invalid_argument("Internal code cannot be empty.");
    }
    validateNhsCode(nhsCode);
    validateParameters(parameters);
    validateParametersBelongToTestType(parameters, testType);
}

std::string Test::getInternalCode() const { return internalCode; }
std::string Test::getNhsCode() const { return nhsCode; }
Client Test::getClient() const { return client; }
ClinicalAnalysisLaboratory Test::getLaboratory() const { return laboratory; }
TestType Test::getTestType() const { return testType; }
std::vector<Parameter> Test::getParameters() const { return parameters; }
std::string Test::getRegistrationDate() const { return registrationDate; }
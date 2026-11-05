#include "../../headers/domain/Parameter.h"
#include <cctype>

Parameter::Parameter(const std::string& code, const std::string& name, const std::string& description, 
                     const std::string& metric, bool isNumericMetric, double min, double max)
    : isNumericMetric(isNumericMetric), minimumReferenceValue(min), maximumReferenceValue(max) {

    validateCode(code);
    validateStringNotEmpty(name, "Name");
    validateStringNotEmpty(description, "Description");
    validateStringNotEmpty(metric, "Metric");

    this->code = code;
    this->name = name;
    this->description = description;
    this->metric = metric;
}

void Parameter::validateCode(const std::string& code) {
    if (code.length() != 5) {
        throw std::invalid_argument("Parameter Code must have exactly 5 alphanumeric characters.");
    }
    for (char c : code) {
        if (!std::isalnum(c)) {
            throw std::invalid_argument("Parameter Code must contain only alphanumeric characters.");
        }
    }
}

void Parameter::validateStringNotEmpty(const std::string& str, const std::string& fieldName) {
    if (str.empty()) {
        throw std::invalid_argument(fieldName + " cannot be empty.");
    }
}

std::string Parameter::getCode() const { return code; }
std::string Parameter::getName() const { return name; }
std::string Parameter::getDescription() const { return description; }
std::string Parameter::getMetric() const { return metric; }
bool Parameter::getIsNumericMetric() const { return isNumericMetric; }
double Parameter::getMinimumReferenceValue() const { return minimumReferenceValue; }
double Parameter::getMaximumReferenceValue() const { return maximumReferenceValue; }
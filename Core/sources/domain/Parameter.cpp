#include "../../headers/domain/Parameter.h"
#include <cctype>
#include <stdexcept>

Parameter::Parameter(const std::string& code, const std::string& name, const std::string& description,
                     const std::string& metric, bool isNumericMetric, double min, double max)
    : isNumericMetric(isNumericMetric), minimumReferenceValue(min), maximumReferenceValue(max) {

    validateCode(code);
    validateName(name);
    validateStringNotEmpty(description, "Description");
    validateMetric(metric);

    if (isNumericMetric) {
        validateReferenceValues(min, max);
    }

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

void Parameter::validateName(const std::string& name) {
    validateStringNotEmpty(name, "Name");

    bool hasLetter = false;
    for (char c : name) {
        if (std::isalpha(c)) {
            hasLetter = true;
            break;
        }
    }

    if (!hasLetter) {
        throw std::invalid_argument("Parameter Name cannot be just numbers. It must contain at least one letter (e.g., 'Vitamin B12').");
    }
}

void Parameter::validateMetric(const std::string& metric) {
    validateStringNotEmpty(metric, "Metric");

    bool hasLetter = false;
    for (char c : metric) {
        if (std::isalpha(c)) {
            hasLetter = true;
            break;
        }
    }

    if (!hasLetter) {
        throw std::invalid_argument("Metric format is invalid. It must contain text/units (e.g., 'mg/dL' or '10^6/uL').");
    }
}

void Parameter::validateReferenceValues(double min, double max) {
    if (min > max) {
        throw std::invalid_argument("Minimum reference value must be less than or equal to the maximum reference value.");
    }
}

std::string Parameter::getCode() const { return code; }
std::string Parameter::getName() const { return name; }
std::string Parameter::getDescription() const { return description; }
std::string Parameter::getMetric() const { return metric; }
bool Parameter::getIsNumericMetric() const { return isNumericMetric; }
double Parameter::getMinimumReferenceValue() const { return minimumReferenceValue; }
double Parameter::getMaximumReferenceValue() const { return maximumReferenceValue; }
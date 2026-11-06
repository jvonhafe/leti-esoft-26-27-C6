#ifndef PARAMETER_H
#define PARAMETER_H

#include <string>
#include <stdexcept>

class Parameter {
protected:
    std::string code;
    std::string name;
    std::string description;
    std::string metric;
    bool isNumericMetric;
    double minimumReferenceValue;
    double maximumReferenceValue;

public:
    static void validateCode(const std::string& code);
    static void validateStringNotEmpty(const std::string& str, const std::string& fieldName);
    static void validateName(const std::string& name);
    static void validateMetric(const std::string& metric);
    static void validateReferenceValues(double min, double max);

    Parameter(const std::string& code, const std::string& name, const std::string& description,
              const std::string& metric, bool isNumericMetric, double min = 0.0, double max = 0.0);

    std::string getCode() const;
    std::string getName() const;
    std::string getDescription() const;
    std::string getMetric() const;
    bool getIsNumericMetric() const;
    double getMinimumReferenceValue() const;
    double getMaximumReferenceValue() const;
};

#endif // PARAMETER_H
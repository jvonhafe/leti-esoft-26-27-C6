#ifndef PARAMETER_H
#define PARAMETER_H

#include <string>
#include <stdexcept>

class Parameter {
private:
    std::string code;
    std::string name;
    std::string description;
    std::string metric;
    double minimumReferenceValue;
    double maximumReferenceValue;

    void validateCode(const std::string& code);
    void validateStringNotEmpty(const std::string& str, const std::string& fieldName);

public:
    Parameter(const std::string& code, const std::string& name, const std::string& description,
              const std::string& metric, double min, double max);

    std::string getCode() const;
    std::string getName() const;
    std::string getDescription() const;
    std::string getMetric() const;
    double getMinimumReferenceValue() const;
    double getMaximumReferenceValue() const;
};

#endif // PARAMETER_H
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
    bool isNumericMetric; // <-- AC11-2: Indica se tem valores de referência
    double minimumReferenceValue;
    double maximumReferenceValue;

    void validateCode(const std::string& code);
    void validateStringNotEmpty(const std::string& str, const std::string& fieldName);

public:
    // Construtor atualizado (min e max têm 0.0 por defeito caso não seja numérico)
    Parameter(const std::string& code, const std::string& name, const std::string& description,
              const std::string& metric, bool isNumericMetric, double min = 0.0, double max = 0.0);

    std::string getCode() const;
    std::string getName() const;
    std::string getDescription() const;
    std::string getMetric() const;
    bool getIsNumericMetric() const; // <-- Novo getter
    double getMinimumReferenceValue() const;
    double getMaximumReferenceValue() const;
};

#endif // PARAMETER_H
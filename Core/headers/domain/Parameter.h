#ifndef PARAMETER_H
#define PARAMETER_H

#include <string>

class Parameter {
private:
    std::string code;
    std::string name;
    std::string description;
    std::string metric;
    double minimumReferenceValue;
    double maximumReferenceValue;

public:
    // Construtor básico (dummy) para compilar
    Parameter(const std::string& code, const std::string& name, const std::string& description, 
              const std::string& metric, double min, double max) 
        : code(code), name(name), description(description), metric(metric), 
          minimumReferenceValue(min), maximumReferenceValue(max) {}
    
    std::string getCode() const { return code; }
};

#endif // PARAMETER_H
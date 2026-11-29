#ifndef PARAMETERCONTROLLER_H
#define PARAMETERCONTROLLER_H

#include <optional>
#include <string>
#include "../domain/Parameter.h"
#include "../domain/IParameterRepository.h"

// US11 - Register a parameter.
// The controller only coordinates the use case: the Parameter is created by the repository (Creator).
class ParameterController {
private:
    IParameterRepository& repository;
    std::optional<Parameter> currentParameter;
    std::string lastError;

public:
    explicit ParameterController(IParameterRepository& repo);

    // Numeric metric (with reference values).
    bool createParameter(const std::string& code, const std::string& name, const std::string& description,
                         const std::string& metric, double min, double max);
    // Non-numeric metric (no reference values).
    bool createParameter(const std::string& code, const std::string& name, const std::string& description,
                         const std::string& metric);

    bool saveParameter();

    std::string getLastError() const;
};

#endif // PARAMETERCONTROLLER_H

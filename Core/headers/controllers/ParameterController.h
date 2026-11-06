#ifndef PARAMETERCONTROLLER_H
#define PARAMETERCONTROLLER_H

#include "../domain/Parameter.h"
#include "../domain/ParameterRepository.h"
#include <string>

class ParameterController {
private:
    ParameterRepository& repository;
    Parameter* currentParameter;
    std::string lastError;

public:
    explicit ParameterController(ParameterRepository& repo);
    ~ParameterController();

    bool createParameter(const std::string& code, const std::string& name, const std::string& description,
                         const std::string& metric, bool isNumericMetric, double min = 0.0, double max = 0.0);
    bool saveParameter();

    std::string getLastError() const;
};

#endif // PARAMETERCONTROLLER_H
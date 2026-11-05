#ifndef PARAMETERCONTROLLER_H
#define PARAMETERCONTROLLER_H

#include "../domain/Parameter.h"
#include "../domain/ParameterRepository.h"

class ParameterController {
private:
    ParameterRepository& repository;
    Parameter* currentParameter;

public:
    explicit ParameterController(ParameterRepository& repo);
    ~ParameterController();

    bool createParameter(const std::string& code, const std::string& name, const std::string& description,
                         const std::string& metric, bool isNumericMetric, double min = 0.0, double max = 0.0);
    bool saveParameter();
};

#endif // PARAMETERCONTROLLER_H
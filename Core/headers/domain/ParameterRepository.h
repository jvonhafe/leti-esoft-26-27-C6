#ifndef PARAMETERREPOSITORY_H
#define PARAMETERREPOSITORY_H

#include <vector>
#include "Parameter.h"

class ParameterRepository {
private:
    std::vector<Parameter> parameters;

public:
    ParameterRepository() = default;
    
    // Retorna false se o código do parâmetro já existir (AC11-3)
    bool save(const Parameter& parameter);
    
    std::vector<Parameter> getParameters() const;
};

#endif // PARAMETERREPOSITORY_H
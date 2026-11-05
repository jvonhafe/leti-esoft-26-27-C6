#include "../../headers/domain/ParameterRepository.h"

bool ParameterRepository::save(const Parameter& parameter) {
    for (const auto& existing : parameters) {
        if (existing.getCode() == parameter.getCode()) {
            return false; // Código já existe (falha no AC11-3)
        }
    }
    parameters.push_back(parameter);
    return true;
}

std::vector<Parameter> ParameterRepository::getParameters() const {
    return parameters;
}
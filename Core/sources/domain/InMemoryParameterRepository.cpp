#include "../../headers/domain/InMemoryParameterRepository.h"

Parameter InMemoryParameterRepository::createParameter(const std::string& code,
                                                       const std::string& name,
                                                       const std::string& description,
                                                       const std::string& metric,
                                                       double minimumReferenceValue,
                                                       double maximumReferenceValue) const {
    return Parameter(code, name, description, metric, true, minimumReferenceValue, maximumReferenceValue);
}

Parameter InMemoryParameterRepository::createParameter(const std::string& code,
                                                       const std::string& name,
                                                       const std::string& description,
                                                       const std::string& metric) const {
    return Parameter(code, name, description, metric, false);
}

bool InMemoryParameterRepository::validateUniqueness(const Parameter& parameter) const {
    return !existsByCode(parameter.getCode());
}

bool InMemoryParameterRepository::save(const Parameter& parameter) {
    if (!validateUniqueness(parameter)) {
        return false;
    }
    parameters.push_back(parameter);
    return true;
}

bool InMemoryParameterRepository::existsByCode(const std::string& code) const {
    for (const auto& existing : parameters) {
        if (existing.getCode() == code) return true;
    }
    return false;
}

std::vector<Parameter> InMemoryParameterRepository::getParameters() const {
    return parameters;
}

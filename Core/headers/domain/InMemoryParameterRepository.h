#ifndef INMEMORYPARAMETERREPOSITORY_H
#define INMEMORYPARAMETERREPOSITORY_H

#include "IParameterRepository.h"

class InMemoryParameterRepository : public IParameterRepository {
private:
    std::vector<Parameter> parameters;

    // AC11-3: the parameter code must be unique.
    bool validateUniqueness(const Parameter& parameter) const;

public:
    Parameter createParameter(const std::string& code,
                              const std::string& name,
                              const std::string& description,
                              const std::string& metric,
                              double minimumReferenceValue,
                              double maximumReferenceValue) const override;
    Parameter createParameter(const std::string& code,
                              const std::string& name,
                              const std::string& description,
                              const std::string& metric) const override;

    bool save(const Parameter& parameter) override;
    bool existsByCode(const std::string& code) const override;
    std::vector<Parameter> getParameters() const override;
};

#endif // INMEMORYPARAMETERREPOSITORY_H

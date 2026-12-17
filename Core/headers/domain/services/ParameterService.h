#ifndef PARAMETERSERVICE_H
#define PARAMETERSERVICE_H

#include <memory>
#include <string>
#include <vector>
#include "../IParameterRepository.h"

class ParameterService {
private:
    std::shared_ptr<IParameterRepository> repo;

public:
    explicit ParameterService(std::shared_ptr<IParameterRepository> repo);

    Parameter create(const std::string& code, const std::string& name,
                     const std::string& description, const std::string& metric,
                     double min, double max) const;
    Parameter create(const std::string& code, const std::string& name,
                     const std::string& description, const std::string& metric) const;

    bool save(const Parameter& parameter);
    bool existsByCode(const std::string& code) const;
    std::vector<Parameter> getAll() const;
};

#endif // PARAMETERSERVICE_H

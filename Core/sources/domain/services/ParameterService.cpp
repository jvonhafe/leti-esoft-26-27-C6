#include "../../../headers/domain/services/ParameterService.h"

ParameterService::ParameterService(std::shared_ptr<IParameterRepository> repo)
    : repo(std::move(repo)) {}

Parameter ParameterService::create(const std::string& code, const std::string& name,
                                   const std::string& description, const std::string& metric,
                                   double min, double max) const {
    return Parameter(code, name, description, metric, true, min, max);
}

Parameter ParameterService::create(const std::string& code, const std::string& name,
                                   const std::string& description, const std::string& metric) const {
    return Parameter(code, name, description, metric, false);
}

bool ParameterService::save(const Parameter& parameter) {
    return repo->save(parameter);
}

bool ParameterService::existsByCode(const std::string& code) const {
    return repo->existsByCode(code);
}

std::vector<Parameter> ParameterService::getAll() const {
    return repo->getParameters();
}

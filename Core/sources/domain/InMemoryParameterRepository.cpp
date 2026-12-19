#include "../../headers/domain/InMemoryParameterRepository.h"
#include <algorithm>
#include <cctype>

static std::string toLowerStr(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return out;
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
    std::string target = toLowerStr(code);
    for (const auto& existing : parameters) {
        if (toLowerStr(existing.getCode()) == target) return true;
    }
    return false;
}

std::vector<Parameter> InMemoryParameterRepository::getParameters() const {
    return parameters;
}

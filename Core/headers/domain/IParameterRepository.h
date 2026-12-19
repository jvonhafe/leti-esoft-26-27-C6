#ifndef IPARAMETERREPOSITORY_H
#define IPARAMETERREPOSITORY_H

#include <vector>
#include <string>
#include "Parameter.h"

// Persistence abstraction for parameters (US11). Any storage mechanism (in-memory,
// relational database, ...) only has to implement this interface.
class IParameterRepository {
public:
    virtual ~IParameterRepository() = default;

    // Returns false (and stores nothing) if the code already exists (AC11-3).
    virtual bool save(const Parameter& parameter) = 0;

    virtual bool existsByCode(const std::string& code) const = 0;
    virtual std::vector<Parameter> getParameters() const = 0;
};

#endif // IPARAMETERREPOSITORY_H

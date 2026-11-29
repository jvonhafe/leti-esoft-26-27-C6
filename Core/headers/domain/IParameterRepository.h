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

    // Creator (GRASP): the repository creates the Parameter objects it will store.
    // Variant for numeric metrics (with reference values) ...
    virtual Parameter createParameter(const std::string& code,
                                      const std::string& name,
                                      const std::string& description,
                                      const std::string& metric,
                                      double minimumReferenceValue,
                                      double maximumReferenceValue) const = 0;
    // ... and variant for non-numeric metrics (no reference values).
    virtual Parameter createParameter(const std::string& code,
                                      const std::string& name,
                                      const std::string& description,
                                      const std::string& metric) const = 0;

    // Returns false (and stores nothing) if the code already exists (AC11-3).
    virtual bool save(const Parameter& parameter) = 0;

    virtual bool existsByCode(const std::string& code) const = 0;
    virtual std::vector<Parameter> getParameters() const = 0;
};

#endif // IPARAMETERREPOSITORY_H

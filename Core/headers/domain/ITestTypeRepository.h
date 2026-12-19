#ifndef ITESTTYPEREPOSITORY_H
#define ITESTTYPEREPOSITORY_H

#include <vector>
#include <string>
#include "TestType.h"

// Persistence abstraction for test types (US10).
class ITestTypeRepository {
public:
    virtual ~ITestTypeRepository() = default;

    // Returns false (and stores nothing) if the Internal Code or the NHS Code already exist.
    virtual bool save(const TestType& testType) = 0;

    virtual bool existsByInternalCode(const std::string& internalCode) const = 0;
    virtual bool existsByNhsCode(const std::string& nhsCode) const = 0;
    virtual std::vector<TestType> getTestTypes() const = 0;
};

#endif // ITESTTYPEREPOSITORY_H

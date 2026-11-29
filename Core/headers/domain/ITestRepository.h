#ifndef ITESTREPOSITORY_H
#define ITESTREPOSITORY_H

#include <vector>
#include <string>
#include "Test.h"

class ITestRepository {
public:
    virtual ~ITestRepository() = default;
    virtual Test createTest(const std::string& nhsCode,
                            const Client& client,
                            const ClinicalAnalysisLaboratory& laboratory,
                            const TestType& testType,
                            const std::vector<Parameter>& parameters) const = 0;

    virtual bool save(const Test& test) = 0;
    virtual bool existsByCode(const std::string& internalCode) const = 0;
    virtual bool existsByNhsCode(const std::string& nhsCode) const = 0;
    virtual std::vector<Test> getAll() const = 0;
    virtual std::string generateNextCode() const = 0;
};

#endif // ITESTREPOSITORY_H
#ifndef INMEMORYTESTREPOSITORY_H
#define INMEMORYTESTREPOSITORY_H

#include "ITestRepository.h"
#include <vector>

class InMemoryTestRepository : public ITestRepository {
private:
    std::vector<Test> tests;

public:
    Test createTest(const std::string& nhsCode,
                    const Client& client,
                    const ClinicalAnalysisLaboratory& laboratory,
                    const TestType& testType,
                    const std::vector<Parameter>& parameters) const override;

    bool save(const Test& test) override;
    bool existsByCode(const std::string& internalCode) const override;
    bool existsByNhsCode(const std::string& nhsCode) const override;
    std::vector<Test> getAll() const override;
    std::string generateNextCode() const override;
};

#endif // INMEMORYTESTREPOSITORY_H
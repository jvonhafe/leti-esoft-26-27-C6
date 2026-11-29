#ifndef INMEMORYTESTTYPEREPOSITORY_H
#define INMEMORYTESTTYPEREPOSITORY_H

#include "ITestTypeRepository.h"

class InMemoryTestTypeRepository : public ITestTypeRepository {
private:
    std::vector<TestType> testTypes;

    // The Internal Code and the NHS Code must each be unique.
    bool validateUniqueness(const TestType& testType) const;

public:
    TestType createTestType(const std::string& internalCode,
                            const std::string& nhsCode,
                            const std::string& description,
                            const std::vector<Parameter>& parameters) const override;

    bool save(const TestType& testType) override;
    bool existsByInternalCode(const std::string& internalCode) const override;
    bool existsByNhsCode(const std::string& nhsCode) const override;
    std::vector<TestType> getTestTypes() const override;
};

#endif // INMEMORYTESTTYPEREPOSITORY_H

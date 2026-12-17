#ifndef TESTTYPESERVICE_H
#define TESTTYPESERVICE_H

#include <memory>
#include <string>
#include <vector>
#include "../ITestTypeRepository.h"

class TestTypeService {
private:
    std::shared_ptr<ITestTypeRepository> repo;

public:
    explicit TestTypeService(std::shared_ptr<ITestTypeRepository> repo);

    TestType create(const std::string& internalCode, const std::string& nhsCode,
                    const std::string& description,
                    const std::vector<Parameter>& parameters) const;

    bool save(const TestType& testType);
    std::vector<TestType> getAll() const;
};

#endif // TESTTYPESERVICE_H

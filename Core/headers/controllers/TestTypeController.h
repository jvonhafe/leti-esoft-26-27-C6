#ifndef TESTTYPECONTROLLER_H
#define TESTTYPECONTROLLER_H

#include <optional>
#include <string>
#include <vector>
#include "../domain/TestType.h"
#include "../domain/ITestTypeRepository.h"
#include "../domain/Parameter.h"

// US10 - Register a test type.
// The controller only coordinates the use case: the TestType is created by the repository (Creator).
class TestTypeController {
private:
    ITestTypeRepository& repository;
    std::optional<TestType> currentTestType;
    std::string lastError;

public:
    explicit TestTypeController(ITestTypeRepository& repo);

    bool createTestType(const std::string& internalCode, const std::string& nhsCode, const std::string& description, const std::vector<Parameter>& selectedParameters);
    bool saveTestType();

    std::string getLastError() const;
};

#endif // TESTTYPECONTROLLER_H

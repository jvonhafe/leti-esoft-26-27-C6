#ifndef TESTTYPECONTROLLER_H
#define TESTTYPECONTROLLER_H

#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "../domain/TestType.h"
#include "../domain/services/TestTypeService.h"
#include "../domain/services/ParameterService.h"

// US10 - Register a test type.
// The controller only coordinates the use case: the TestType is created by the repository (Creator).
class TestTypeController {
private:
    std::shared_ptr<TestTypeService> testTypeService;
    std::shared_ptr<ParameterService> parameterService;
    std::optional<TestType> currentTestType;
    std::string lastError;

public:
    TestTypeController();
    TestTypeController(std::shared_ptr<TestTypeService> testTypeService,
                       std::shared_ptr<ParameterService> parameterService);

    std::vector<Parameter> getParameters() const;

    bool createTestType(const std::string& internalCode, const std::string& nhsCode, const std::string& description, const std::vector<Parameter>& selectedParameters);
    bool saveTestType();

    std::string getLastError() const;
};

#endif // TESTTYPECONTROLLER_H

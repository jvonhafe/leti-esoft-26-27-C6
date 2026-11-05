#ifndef TESTTYPECONTROLLER_H
#define TESTTYPECONTROLLER_H

#include "../domain/TestType.h"
#include "../domain/TestTypeRepository.h"
#include "../domain/Parameter.h"

class TestTypeController {
private:
    TestTypeRepository& repository;
    TestType* currentTestType;

public:
    explicit TestTypeController(TestTypeRepository& repo);
    ~TestTypeController();

    bool createTestType(const std::string& internalCode, const std::string& nhsCode, const std::string& description, const std::vector<Parameter>& selectedParameters);
    bool saveTestType();
};

#endif // TESTTYPECONTROLLER_H
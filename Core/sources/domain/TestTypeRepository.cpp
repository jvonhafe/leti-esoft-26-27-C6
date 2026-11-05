#include "../../headers/domain/TestTypeRepository.h"

bool TestTypeRepository::save(const TestType& testType) {
    for (const auto& existing : testTypes) {
        if (existing.getInternalCode() == testType.getInternalCode()) {
            return false; // Internal Code duplicado
        }
        if (existing.getNhsCode() == testType.getNhsCode()) {
            return false; // NHS Code duplicado
        }
    }
    testTypes.push_back(testType);
    return true;
}

std::vector<TestType> TestTypeRepository::getTestTypes() const {
    return testTypes;
}
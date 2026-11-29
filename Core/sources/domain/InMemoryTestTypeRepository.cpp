#include "../../headers/domain/InMemoryTestTypeRepository.h"

TestType InMemoryTestTypeRepository::createTestType(const std::string& internalCode,
                                                    const std::string& nhsCode,
                                                    const std::string& description,
                                                    const std::vector<Parameter>& parameters) const {
    return TestType(internalCode, nhsCode, description, parameters);
}

bool InMemoryTestTypeRepository::validateUniqueness(const TestType& testType) const {
    return !existsByInternalCode(testType.getInternalCode()) &&
           !existsByNhsCode(testType.getNhsCode());
}

bool InMemoryTestTypeRepository::save(const TestType& testType) {
    if (!validateUniqueness(testType)) {
        return false;
    }
    testTypes.push_back(testType);
    return true;
}

bool InMemoryTestTypeRepository::existsByInternalCode(const std::string& internalCode) const {
    for (const auto& existing : testTypes) {
        if (existing.getInternalCode() == internalCode) return true;
    }
    return false;
}

bool InMemoryTestTypeRepository::existsByNhsCode(const std::string& nhsCode) const {
    for (const auto& existing : testTypes) {
        if (existing.getNhsCode() == nhsCode) return true;
    }
    return false;
}

std::vector<TestType> InMemoryTestTypeRepository::getTestTypes() const {
    return testTypes;
}

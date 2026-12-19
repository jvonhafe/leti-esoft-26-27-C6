#include "../../headers/domain/InMemoryTestTypeRepository.h"
#include <algorithm>
#include <cctype>

static std::string toLowerStr(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return out;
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
    std::string target = toLowerStr(nhsCode);
    for (const auto& existing : testTypes) {
        if (toLowerStr(existing.getNhsCode()) == target) return true;
    }
    return false;
}

std::vector<TestType> InMemoryTestTypeRepository::getTestTypes() const {
    return testTypes;
}

#include "../../headers/domain/InMemoryTestRepository.h"
#include <cstdio>
#include <ctime>

Test InMemoryTestRepository::createTest(const std::string& nhsCode,
                                        const Client& client,
                                        const ClinicalAnalysisLaboratory& laboratory,
                                        const TestType& testType,
                                        const std::vector<Parameter>& parameters) const {
    std::time_t now = std::time(nullptr);
    char dateBuf[20];
    std::strftime(dateBuf, sizeof(dateBuf), "%Y-%m-%d %H:%M", std::localtime(&now));
    return Test(generateNextCode(), nhsCode, client, laboratory, testType, parameters, dateBuf);
}

bool InMemoryTestRepository::save(const Test& test) {
    if (existsByCode(test.getInternalCode()) || existsByNhsCode(test.getNhsCode())) {
        return false;
    }
    tests.push_back(test);
    return true;
}

bool InMemoryTestRepository::existsByCode(const std::string& internalCode) const {
    for (const auto& t : tests) {
        if (t.getInternalCode() == internalCode) return true;
    }
    return false;
}

bool InMemoryTestRepository::existsByNhsCode(const std::string& nhsCode) const {
    for (const auto& t : tests) {
        if (t.getNhsCode() == nhsCode) return true;
    }
    return false;
}

std::vector<Test> InMemoryTestRepository::getAll() const {
    return tests;
}

std::string InMemoryTestRepository::generateNextCode() const {
    char buffer[13];
    std::snprintf(buffer, sizeof(buffer), "%012zu", tests.size() + 1);
    return std::string(buffer);
}
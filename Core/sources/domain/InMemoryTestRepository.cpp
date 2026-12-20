#include "../../headers/domain/InMemoryTestRepository.h"
#include <cstdio>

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

std::vector<Test> InMemoryTestRepository::getTestsAwaitingSamples(const std::string& laboratoryCode) const {
    std::vector<Test> result;
    for (const auto& t : tests) {
        if (t.getLaboratory().getCode() == laboratoryCode && !t.hasSamples()) {
            result.push_back(t);
        }
    }
    return result;
}

bool InMemoryTestRepository::recordSamples(const std::string& internalCode, const std::vector<Sample>& samples) {
    for (auto& t : tests) {
        if (t.getInternalCode() == internalCode) {
            t.addSamples(samples);
            return true;
        }
    }
    return false;
}

std::optional<Test> InMemoryTestRepository::findBySampleBarcode(const std::string& barcode) const {
    for (const auto& t : tests) {
        if (t.hasSampleBarcode(barcode)) {
            return t;
        }
    }
    return std::nullopt;
}

bool InMemoryTestRepository::recordResultsByBarcode(const std::string& barcode, const std::vector<ResultEntry>& entries) {
    for (auto& t : tests) {
        if (t.hasSampleBarcode(barcode)) {
            t.recordResults(entries);
            return true;
        }
    }
    return false;
}

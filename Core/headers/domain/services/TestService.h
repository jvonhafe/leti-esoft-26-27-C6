#ifndef TESTSERVICE_H
#define TESTSERVICE_H

#include <memory>
#include <string>
#include <vector>
#include "../ITestRepository.h"

class TestService {
private:
    std::shared_ptr<ITestRepository> repo;

public:
    explicit TestService(std::shared_ptr<ITestRepository> repo);

    Test create(const std::string& nhsCode, const Client& client,
                const ClinicalAnalysisLaboratory& laboratory,
                const TestType& testType,
                const std::vector<Parameter>& parameters) const;

    bool save(const Test& test);
    bool existsByNhsCode(const std::string& nhsCode) const;
    std::vector<Test> getAll() const;
    std::vector<Test> getCompletedTestsByClient(const std::string& citizenCardNumber) const;

    std::vector<Test> getTestsAwaitingSamples(const std::string& laboratoryCode) const;
    bool recordSamples(const std::string& internalCode, const std::vector<Sample>& samples);
    std::optional<Test> findBySampleBarcode(const std::string& barcode) const;
    bool recordResultsByBarcode(const std::string& barcode, const std::vector<ResultEntry>& entries);
};

#endif // TESTSERVICE_H

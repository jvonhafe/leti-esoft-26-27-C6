#ifndef INMEMORYTESTREPOSITORY_H
#define INMEMORYTESTREPOSITORY_H

#include "ITestRepository.h"
#include <vector>

class InMemoryTestRepository : public ITestRepository {
private:
    std::vector<Test> tests;

public:
    bool save(const Test& test) override;
    bool existsByCode(const std::string& internalCode) const override;
    bool existsByNhsCode(const std::string& nhsCode) const override;
    std::vector<Test> getAll() const override;
    std::string generateNextCode() const override;
    std::vector<Test> getTestsAwaitingSamples(const std::string& laboratoryCode) const override;
    bool recordSamples(const std::string& internalCode, const std::vector<Sample>& samples) override;
    std::optional<Test> findBySampleBarcode(const std::string& barcode) const override;
    bool recordResultsByBarcode(const std::string& barcode, const std::vector<ResultEntry>& entries) override;
};

#endif // INMEMORYTESTREPOSITORY_H
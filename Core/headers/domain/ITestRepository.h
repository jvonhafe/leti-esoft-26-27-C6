#ifndef ITESTREPOSITORY_H
#define ITESTREPOSITORY_H

#include <vector>
#include <string>
#include <optional>
#include "Test.h"
#include "Sample.h"

class ITestRepository {
public:
    virtual ~ITestRepository() = default;
    
    virtual bool save(const Test& test) = 0;
    virtual bool existsByCode(const std::string& internalCode) const = 0;
    virtual bool existsByNhsCode(const std::string& nhsCode) const = 0;
    virtual std::vector<Test> getAll() const = 0;
    virtual std::string generateNextCode() const = 0;
    virtual std::vector<Test> getTestsAwaitingSamples(const std::string& laboratoryCode) const = 0;
    virtual bool recordSamples(const std::string& internalCode, const std::vector<Sample>& samples) = 0;
    virtual std::optional<Test> findBySampleBarcode(const std::string& barcode) const = 0;
};

#endif // ITESTREPOSITORY_H
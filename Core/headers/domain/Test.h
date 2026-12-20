#ifndef TEST_H
#define TEST_H

#include <string>
#include <vector>
#include <optional>
#include "Client.h"
#include "ClinicalAnalysisLaboratory.h"
#include "TestType.h"
#include "Parameter.h"
#include "TestResult.h"
#include "Report.h"
#include "Sample.h"
#include "ResultEntry.h"

class Test {
private:
    std::string internalCode;
    std::string nhsCode;
    Client client;
    ClinicalAnalysisLaboratory laboratory;
    TestType testType;
    std::vector<Parameter> parameters;
    std::string registrationDate;
    std::vector<TestResult> results;
    std::optional<Report> report;
    std::vector<Sample> samples;

public:
    static void validateNhsCode(const std::string& nhsCode);
    static void validateParameters(const std::vector<Parameter>& parameters);
    static void validateParametersBelongToTestType(const std::vector<Parameter>& parameters, const TestType& testType);
    void addResult(const TestResult& result);
    // US50: records, at once, the results of ALL the parameters of the test (the Test creates the TestResult objects).
    // Throws if there are no samples, if results were already recorded, or if any entry is invalid / missing / duplicated.
    void recordResults(const std::vector<ResultEntry>& entries);
    bool hasResults() const;
    std::vector<TestResult> getResults() const;
    std::optional<TestResult> getResultForParameter(const std::string& parameterCode) const;

    void setReport(const Report& report);
    bool hasReport() const;
    const std::optional<Report>& getReport() const;

    Test(const std::string& internalCode,
         const std::string& nhsCode,
         const Client& client,
         const ClinicalAnalysisLaboratory& laboratory,
         const TestType& testType,
         const std::vector<Parameter>& parameters,
         const std::string& registrationDate);

    std::string getInternalCode() const;
    std::string getNhsCode() const;
    Client getClient() const;
    ClinicalAnalysisLaboratory getLaboratory() const;
    TestType getTestType() const;
    std::vector<Parameter> getParameters() const;
    std::string getRegistrationDate() const;

    const std::vector<Sample>& getSamples() const;
    bool hasSamples() const;
    bool hasSampleBarcode(const std::string& barcode) const;
    void addSamples(const std::vector<Sample>& newSamples);
};

#endif // TEST_H
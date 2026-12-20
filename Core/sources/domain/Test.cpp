#include "../../headers/domain/Test.h"
#include <stdexcept>
#include <cctype>

void Test::validateNhsCode(const std::string& nhsCode) {
    if (nhsCode.length() != 12) {
        throw std::invalid_argument("Test NHS code must have exactly 12 alphanumeric characters.");
    }
    for (char c : nhsCode) {
        if (!std::isalnum(static_cast<unsigned char>(c))) {
            throw std::invalid_argument("Test NHS code must be alphanumeric.");
        }
    }
}

void Test::validateParameters(const std::vector<Parameter>& parameters) {
    if (parameters.empty()) {
        throw std::invalid_argument("At least one parameter must be selected for the test.");
    }
}

void Test::validateParametersBelongToTestType(const std::vector<Parameter>& parameters, const TestType& testType) {
    for (const auto& selected : parameters) {
        bool found = false;
        for (const auto& allowed : testType.getParameters()) {
            if (allowed.getCode() == selected.getCode()) { found = true; break; }
        }
        if (!found) {
            throw std::invalid_argument("Parameter " + selected.getCode() + " does not belong to the selected test type.");
        }
    }
}

Test::Test(const std::string& internalCode,
           const std::string& nhsCode,
           const Client& client,
           const ClinicalAnalysisLaboratory& laboratory,
           const TestType& testType,
           const std::vector<Parameter>& parameters,
           const std::string& registrationDate)
    : internalCode(internalCode),
      nhsCode(nhsCode),
      client(client),
      laboratory(laboratory),
      testType(testType),
      parameters(parameters),
      registrationDate(registrationDate) {
    if (internalCode.empty()) {
        throw std::invalid_argument("Internal code cannot be empty.");
    }
    validateNhsCode(nhsCode);
    validateParameters(parameters);
    validateParametersBelongToTestType(parameters, testType);
}

std::string Test::getInternalCode() const { return internalCode; }
std::string Test::getNhsCode() const { return nhsCode; }
Client Test::getClient() const { return client; }
ClinicalAnalysisLaboratory Test::getLaboratory() const { return laboratory; }
TestType Test::getTestType() const { return testType; }
std::vector<Parameter> Test::getParameters() const { return parameters; }
std::string Test::getRegistrationDate() const { return registrationDate; }

void Test::recordResults(const std::vector<ResultEntry>& entries) {
    if (!hasSamples()) {
        throw std::logic_error("Results cannot be recorded: no samples were collected for this test.");
    }
    if (hasResults()) {
        throw std::logic_error("Results were already recorded for this test.");
    }
    if (entries.empty()) {
        throw std::invalid_argument("At least one result must be provided.");
    }

    std::vector<TestResult> newResults;
    for (const auto& e : entries) {
        const Parameter* param = nullptr;
        for (const auto& p : parameters) {
            if (p.getCode() == e.parameterCode) { param = &p; break; }
        }
        if (param == nullptr) {
            throw std::invalid_argument("Parameter " + e.parameterCode + " does not belong to this test.");
        }
        for (const auto& r : newResults) {
            if (r.getParameterCode() == e.parameterCode) {
                throw std::invalid_argument("Duplicate result for parameter " + e.parameterCode + ".");
            }
        }

        TestResult result(e.parameterCode, e.value, e.date, e.time); // validates value, date and time

        if (param->getIsNumericMetric()) {
            size_t pos = 0;
            try {
                std::stod(e.value, &pos);
            } catch (const std::exception&) {
                pos = 0;
            }
            std::string rest = e.value.substr(pos);
            if (pos == 0 || rest.find_first_not_of(" \t") != std::string::npos) {
                throw std::invalid_argument("The value of parameter " + e.parameterCode + " must be numeric.");
            }
        }

        // The analysis cannot happen before the sample collection (registration of the test).
        if (e.date + " " + e.time < registrationDate) {
            throw std::invalid_argument("The analysis date/time of parameter " + e.parameterCode +
                                        " cannot be before the sample collection (" + registrationDate + ").");
        }
        newResults.push_back(result);
    }

    for (const auto& p : parameters) {
        bool found = false;
        for (const auto& r : newResults) {
            if (r.getParameterCode() == p.getCode()) { found = true; break; }
        }
        if (!found) {
            throw std::invalid_argument("Missing result for parameter " + p.getCode() + ".");
        }
    }
    results = newResults; // all-or-nothing
}

bool Test::hasResults() const { return !results.empty(); }

void Test::addResult(const TestResult& result) {
    bool belongs = false;
    for (const auto& p : parameters) {
        if (p.getCode() == result.getParameterCode()) {
            belongs = true;
            break;
        }
    }
    if (!belongs) {
        throw std::invalid_argument("Parameter " + result.getParameterCode() + " does not belong to this test.");
    }
    results.push_back(result);
}

std::vector<TestResult> Test::getResults() const { return results; }

std::optional<TestResult> Test::getResultForParameter(const std::string& parameterCode) const {
    for (const auto& r : results) {
        if (r.getParameterCode() == parameterCode) {
            return r;
        }
    }
    return std::nullopt;
}

void Test::setReport(const Report& newReport) {
    for (const auto& p : parameters) {
        if (!getResultForParameter(p.getCode()).has_value()) {
            throw std::invalid_argument("Cannot add report: missing result for parameter " + p.getCode() + ".");
        }
    }
    this->report = newReport;
}

bool Test::hasReport() const { return report.has_value(); }

const std::optional<Report>& Test::getReport() const { return report; }

const std::vector<Sample>& Test::getSamples() const {
    return samples;
}

bool Test::hasSamples() const {
    return !samples.empty();
}

bool Test::hasSampleBarcode(const std::string& barcode) const {
    for (const auto& sample : samples) {
        if (sample.getBarcode() == barcode) {
            return true;
        }
    }
    return false;
}

void Test::addSamples(const std::vector<Sample>& newSamples) {
    if (!samples.empty()) {
        throw std::logic_error("Samples have already been recorded for this test.");
    }
    if (newSamples.empty()) {
        throw std::invalid_argument("At least one sample must be recorded.");
    }
    samples = newSamples;
}

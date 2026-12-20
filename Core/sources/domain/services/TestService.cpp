#include "../../../headers/domain/services/TestService.h"
#include <ctime>
#include <algorithm>

TestService::TestService(std::shared_ptr<ITestRepository> repo)
    : repo(std::move(repo)) {}

Test TestService::create(const std::string& nhsCode, const Client& client,
                         const ClinicalAnalysisLaboratory& laboratory,
                         const TestType& testType,
                         const std::vector<Parameter>& parameters) const {
    std::time_t now = std::time(nullptr);
    char dateBuf[20];
    std::strftime(dateBuf, sizeof(dateBuf), "%Y-%m-%d %H:%M", std::localtime(&now));
    return Test(repo->generateNextCode(), nhsCode, client, laboratory, testType, parameters, dateBuf);
}

bool TestService::save(const Test& test) {
    return repo->save(test);
}

bool TestService::existsByNhsCode(const std::string& nhsCode) const {
    return repo->existsByNhsCode(nhsCode);
}

std::vector<Test> TestService::getAll() const {
    return repo->getAll();
}

std::vector<Test> TestService::getCompletedTestsByClient(const std::string& citizenCardNumber) const {
    std::vector<Test> completed;
    for (const auto& t : repo->getAll()) {
        if (t.getClient().getCitizenCardNumber() == citizenCardNumber && t.hasReport()) {
            completed.push_back(t);
        }
    }
    // AC31-2: descending order of registration/sample collection date (most recent first)
    std::sort(completed.begin(), completed.end(),
              [](const Test& a, const Test& b) {
                  return a.getRegistrationDate() > b.getRegistrationDate();
              });
    return completed;
}

std::vector<Test> TestService::getTestsAwaitingSamples(const std::string& laboratoryCode) const {
    return repo->getTestsAwaitingSamples(laboratoryCode);
}

bool TestService::recordSamples(const std::string& internalCode, const std::vector<Sample>& samples) {
    return repo->recordSamples(internalCode, samples);
}

std::optional<Test> TestService::findBySampleBarcode(const std::string& barcode) const {
    return repo->findBySampleBarcode(barcode);
}

bool TestService::recordResultsByBarcode(const std::string& barcode, const std::vector<ResultEntry>& entries) {
    return repo->recordResultsByBarcode(barcode, entries);
}

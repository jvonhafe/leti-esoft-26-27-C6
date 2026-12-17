#include "../../../headers/domain/services/TestService.h"
#include <ctime>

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

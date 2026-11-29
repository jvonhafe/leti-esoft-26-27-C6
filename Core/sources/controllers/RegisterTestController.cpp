#include "../../headers/controllers/RegisterTestController.h"
#include <ctime>
#include <cstdio>

RegisterTestController::RegisterTestController(ITestRepository& testRepo,
                                               ILaboratoryRepository& labRepo,
                                               IClientRepository& clientRepo,
                                               TestTypeRepository& testTypeRepo)
    : testRepo(testRepo),
      labRepo(labRepo),
      clientRepo(clientRepo),
      testTypeRepo(testTypeRepo),
      currentTest(nullptr) {}

RegisterTestController::~RegisterTestController() {
    delete currentTest;
}

std::vector<ClinicalAnalysisLaboratory> RegisterTestController::getLaboratories() const {
    return labRepo.getAll();
}

std::optional<Client> RegisterTestController::getClientByTin(const std::string& tin) const {
    return clientRepo.findByTin(tin);
}

std::vector<TestType> RegisterTestController::getTestTypes() const {
    return testTypeRepo.getTestTypes();
}

bool RegisterTestController::createTest(const std::string& nhsCode,
                                        const Client& client,
                                        const ClinicalAnalysisLaboratory& laboratory,
                                        const TestType& testType,
                                        const std::vector<Parameter>& selectedParameters) {
    lastError.clear();
    if (testRepo.existsByNhsCode(nhsCode)) {
        lastError = "A test with this NHS code already exists.";
        return false;
    }

    try {
        std::string internalCode = testRepo.generateNextCode();

        std::time_t now = std::time(nullptr);
        char dateBuf[20];
        std::strftime(dateBuf, sizeof(dateBuf), "%Y-%m-%d %H:%M", std::localtime(&now));

        delete currentTest;
        currentTest = new Test(internalCode, nhsCode, client, laboratory, testType, selectedParameters, dateBuf);
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        currentTest = nullptr;
        return false;
    }
}

bool RegisterTestController::saveTest() {
    if (currentTest == nullptr) {
        lastError = "No test created to save.";
        return false;
    }
    if (!testRepo.save(*currentTest)) {
        lastError = "Duplicate test internal code or NHS code.";
        return false;
    }
    return true;
}

std::string RegisterTestController::getLastError() const {
    return lastError;
}

const Test* RegisterTestController::getCurrentTest() const {
    return currentTest;
}
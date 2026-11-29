#include "../../headers/controllers/RegisterTestController.h"

RegisterTestController::RegisterTestController(ITestRepository& testRepo,
                                               ILaboratoryRepository& labRepo,
                                               IClientRepository& clientRepo,
                                               ITestTypeRepository& testTypeRepo)
    : testRepo(testRepo),
      labRepo(labRepo),
      clientRepo(clientRepo),
      testTypeRepo(testTypeRepo),
      currentTest(std::nullopt) {}

RegisterTestController::~RegisterTestController() = default;

std::vector<ClinicalAnalysisLaboratory> RegisterTestController::getLaboratories() const {
    return labRepo.getAll();
}

std::optional<Client> RegisterTestController::getClientByTin(const std::string& tin) const {
    return clientRepo.findByTin(tin);
}

std::optional<Client> RegisterTestController::getClientByCitizenCardNumber(const std::string& citizenCardNumber) const {
    return clientRepo.findByCitizenCardNumber(citizenCardNumber);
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
    currentTest.reset();

    // AC21-2: the laboratory must be one of the registered laboratories.
    if (!labRepo.existsByCode(laboratory.getCode())) {
        lastError = "The selected laboratory is not registered.";
        return false;
    }
    // The test is registered for a registered client (US21).
    if (!clientRepo.existsByCitizenCardNumber(client.getCitizenCardNumber())) {
        lastError = "The client is not registered.";
        return false;
    }
    if (testRepo.existsByNhsCode(nhsCode)) {
        lastError = "A test with this NHS code already exists.";
        return false;
    }

    try {
        // The Test is created by the repository (Creator), not by the controller.
        currentTest = testRepo.createTest(nhsCode, client, laboratory, testType, selectedParameters);
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool RegisterTestController::saveTest() {
    if (!currentTest.has_value()) {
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
    return currentTest.has_value() ? &*currentTest : nullptr;
}
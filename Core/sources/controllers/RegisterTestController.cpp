#include "../../headers/controllers/RegisterTestController.h"
#include "../../headers/controllers/App.h"
#include <exception>

RegisterTestController::RegisterTestController()
    : testService(App::getInstance()->getTestService()),
      labService(App::getInstance()->getLaboratoryService()),
      clientService(App::getInstance()->getClientService()),
      testTypeService(App::getInstance()->getTestTypeService()),
      currentTest(std::nullopt) {}

RegisterTestController::RegisterTestController(std::shared_ptr<TestService> testService,
                                               std::shared_ptr<LaboratoryService> labService,
                                               std::shared_ptr<ClientService> clientService,
                                               std::shared_ptr<TestTypeService> testTypeService)
    : testService(std::move(testService)),
      labService(std::move(labService)),
      clientService(std::move(clientService)),
      testTypeService(std::move(testTypeService)),
      currentTest(std::nullopt) {}

std::vector<ClinicalAnalysisLaboratory> RegisterTestController::getLaboratories() const {
    return labService->getAll();
}

std::optional<Client> RegisterTestController::getClientByTin(const std::string& tin) const {
    return clientService->findByTin(tin);
}

std::optional<Client> RegisterTestController::getClientByCitizenCardNumber(const std::string& citizenCardNumber) const {
    return clientService->findByCitizenCardNumber(citizenCardNumber);
}

std::vector<TestType> RegisterTestController::getTestTypes() const {
    return testTypeService->getAll();
}

bool RegisterTestController::createTest(const std::string& nhsCode,
                                        const Client& client,
                                        const ClinicalAnalysisLaboratory& laboratory,
                                        const TestType& testType,
                                        const std::vector<Parameter>& selectedParameters) {
    lastError.clear();
    currentTest.reset();

    // AC21-2: the laboratory must be one of the registered laboratories.
    if (!labService->existsByCode(laboratory.getCode())) {
        lastError = "The selected laboratory is not registered.";
        return false;
    }
    // The test is registered for a registered client (US21).
    if (!clientService->existsByCitizenCardNumber(client.getCitizenCardNumber())) {
        lastError = "The client is not registered.";
        return false;
    }
    if (testService->existsByNhsCode(nhsCode)) {
        lastError = "A test with this NHS code already exists.";
        return false;
    }

    try {
        // The Test is created by the repository (Creator), not by the controller.
        currentTest = testService->create(nhsCode, client, laboratory, testType, selectedParameters);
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
    if (!testService->save(*currentTest)) {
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
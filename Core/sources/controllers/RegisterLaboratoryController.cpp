#include "../../headers/controllers/RegisterLaboratoryController.h"
#include "../../headers/controllers/App.h"
#include <exception>

RegisterLaboratoryController::RegisterLaboratoryController()
    : labService(App::getInstance()->getLaboratoryService()),
      testTypeService(App::getInstance()->getTestTypeService()) {}

RegisterLaboratoryController::RegisterLaboratoryController(std::shared_ptr<LaboratoryService> labService,
                                                           std::shared_ptr<TestTypeService> testTypeService)
    : labService(std::move(labService)), testTypeService(std::move(testTypeService)) {}

std::vector<TestType> RegisterLaboratoryController::getTestTypes() const {
    return testTypeService->getAll();
}

bool RegisterLaboratoryController::createLaboratory(const std::string& code,
                                                    const std::string& name,
                                                    const std::string& address,
                                                    const std::string& phoneNumber,
                                                    const std::string& tin,
                                                    const std::vector<TestType>& selectedTestTypes) {
    lastError.clear();
    currentLaboratory.reset();

    if (selectedTestTypes.empty()) {
        lastError = "At least one supported test type must be selected.";
        return false;
    }

    try {
        currentLaboratory = labService->create(code, name, address, phoneNumber, tin, selectedTestTypes);
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool RegisterLaboratoryController::saveLaboratory() {
    if (!currentLaboratory.has_value()) {
        lastError = "No laboratory created to save.";
        return false;
    }

    if (!labService->save(*currentLaboratory)) {
        lastError = "A clinical analysis laboratory with this Code is already registered.";
        return false;
    }

    lastError.clear();
    return true;
}

const std::optional<ClinicalAnalysisLaboratory>& RegisterLaboratoryController::getCurrentLaboratory() const {
    return currentLaboratory;
}

std::string RegisterLaboratoryController::getLastError() const {
    return lastError;
}

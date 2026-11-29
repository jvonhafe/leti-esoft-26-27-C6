#include "../../headers/controllers/RegisterLaboratoryController.h"
#include <exception>

RegisterLaboratoryController::RegisterLaboratoryController(ILaboratoryRepository& labRepo,
                                                           ITestTypeRepository& testTypeRepo)
    : labRepo(labRepo), testTypeRepo(testTypeRepo) {}

std::vector<TestType> RegisterLaboratoryController::getTestTypes() const {
    return testTypeRepo.getTestTypes();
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
        currentLaboratory = labRepo.createLaboratory(code, name, address, phoneNumber, tin, selectedTestTypes);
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

    if (!labRepo.save(*currentLaboratory)) {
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

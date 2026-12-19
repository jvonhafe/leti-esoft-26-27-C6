#include "../../headers/controllers/RegisterLaboratoryController.h"
#include "../../headers/controllers/App.h"
#include <exception>

RegisterLaboratoryController::RegisterLaboratoryController()
    : labService(App::getInstance()->getLaboratoryService()) {}

RegisterLaboratoryController::RegisterLaboratoryController(std::shared_ptr<LaboratoryService> labService)
    : labService(std::move(labService)) {}

bool RegisterLaboratoryController::createLaboratory(const std::string& code,
                                                    const std::string& address,
                                                    const std::string& phoneNumber,
                                                    const std::string& emailAddress,
                                                    const std::string& openingHour,
                                                    const std::string& closingHour) {
    lastError.clear();
    currentLaboratory.reset();

    try {
        currentLaboratory = labService->create(code, address, phoneNumber, emailAddress, openingHour, closingHour);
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
        if (labService->existsByCode(currentLaboratory->getCode())) {
            lastError = "A clinical analysis laboratory with this Code is already registered.";
        } else if (labService->existsByPhoneNumber(currentLaboratory->getPhoneNumber())) {
            lastError = "A clinical analysis laboratory with this Phone Number is already registered.";
        } else if (labService->existsByEmailAddress(currentLaboratory->getEmailAddress())) {
            lastError = "A clinical analysis laboratory with this E-mail Address is already registered.";
        } else {
            lastError = "The clinical analysis laboratory could not be saved.";
        }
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

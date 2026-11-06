#include "../../headers/controllers/ParameterController.h"
#include <stdexcept>

ParameterController::ParameterController(ParameterRepository& repo)
    : repository(repo), currentParameter(nullptr), lastError("") {}

ParameterController::~ParameterController() {
    delete currentParameter;
}

bool ParameterController::createParameter(const std::string& code, const std::string& name, const std::string& description,
                                          const std::string& metric, bool isNumericMetric, double min, double max) {
    try {
        currentParameter = new Parameter(code, name, description, metric, isNumericMetric, min, max);
        lastError = "";
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool ParameterController::saveParameter() {
    if (currentParameter != nullptr) {
        bool success = repository.save(*currentParameter);
        if (success) {
            delete currentParameter;
            currentParameter = nullptr;
            lastError = "";
        } else {
            lastError = "Parameter Code already exists in the system!";
        }
        return success;
    }
    lastError = "No parameter data to save.";
    return false;
}

std::string ParameterController::getLastError() const {
    return lastError;
}
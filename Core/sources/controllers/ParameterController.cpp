#include "../../headers/controllers/ParameterController.h"

ParameterController::ParameterController(ParameterRepository& repo) 
    : repository(repo), currentParameter(nullptr) {}

ParameterController::~ParameterController() {
    delete currentParameter;
}

bool ParameterController::createParameter(const std::string& code, const std::string& name, const std::string& description, 
                                          const std::string& metric, bool isNumericMetric, double min, double max) {
    try {
        currentParameter = new Parameter(code, name, description, metric, isNumericMetric, min, max);
        return true;
    } catch (...) {
        return false;
    }
}

bool ParameterController::saveParameter() {
    if (currentParameter != nullptr) {
        bool success = repository.save(*currentParameter);
        if (success) {
            delete currentParameter;
            currentParameter = nullptr;
        }
        return success;
    }
    return false;
}
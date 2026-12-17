#include "../../headers/controllers/ParameterController.h"
#include "../../headers/controllers/App.h"
#include <exception>

ParameterController::ParameterController()
    : service(App::getInstance()->getParameterService()) {}

ParameterController::ParameterController(std::shared_ptr<ParameterService> service)
    : service(std::move(service)) {}

bool ParameterController::createParameter(const std::string& code, const std::string& name, const std::string& description,
                                          const std::string& metric, double min, double max) {
    lastError.clear();
    currentParameter.reset();
    try {
        currentParameter = service->create(code, name, description, metric, min, max);
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool ParameterController::createParameter(const std::string& code, const std::string& name, const std::string& description,
                                          const std::string& metric) {
    lastError.clear();
    currentParameter.reset();
    try {
        currentParameter = service->create(code, name, description, metric);
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool ParameterController::saveParameter() {
    if (!currentParameter.has_value()) {
        lastError = "No parameter data to save.";
        return false;
    }
    if (!service->save(*currentParameter)) {
        lastError = "Parameter Code already exists in the system!";
        return false;
    }
    currentParameter.reset();
    lastError.clear();
    return true;
}

std::string ParameterController::getLastError() const {
    return lastError;
}

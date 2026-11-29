#include "../../headers/controllers/TestTypeController.h"
#include <exception>

TestTypeController::TestTypeController(ITestTypeRepository& repo)
    : repository(repo) {}

bool TestTypeController::createTestType(const std::string& internalCode, const std::string& nhsCode, const std::string& description, const std::vector<Parameter>& selectedParameters) {
    lastError.clear();
    currentTestType.reset();
    try {
        currentTestType = repository.createTestType(internalCode, nhsCode, description, selectedParameters);
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();   // validations failed (e.g. internal code does not have 4 digits)
        return false;
    }
}

bool TestTypeController::saveTestType() {
    if (!currentTestType.has_value()) {
        lastError = "No test type data to save.";
        return false;
    }
    if (!repository.save(*currentTestType)) {
        lastError = "Internal Code or NHS Code already exists!";
        return false;
    }
    currentTestType.reset();
    lastError.clear();
    return true;
}

std::string TestTypeController::getLastError() const {
    return lastError;
}

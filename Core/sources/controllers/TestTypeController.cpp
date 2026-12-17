#include "../../headers/controllers/TestTypeController.h"
#include "../../headers/controllers/App.h"
#include <exception>

TestTypeController::TestTypeController()
    : testTypeService(App::getInstance()->getTestTypeService()),
      parameterService(App::getInstance()->getParameterService()) {}

TestTypeController::TestTypeController(std::shared_ptr<TestTypeService> testTypeService,
                                       std::shared_ptr<ParameterService> parameterService)
    : testTypeService(std::move(testTypeService)),
      parameterService(std::move(parameterService)) {}

std::vector<Parameter> TestTypeController::getParameters() const {
    return parameterService->getAll();
}

bool TestTypeController::createTestType(const std::string& internalCode, const std::string& nhsCode, const std::string& description, const std::vector<Parameter>& selectedParameters) {
    lastError.clear();
    currentTestType.reset();
    try {
        currentTestType = testTypeService->create(internalCode, nhsCode, description, selectedParameters);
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
    if (!testTypeService->save(*currentTestType)) {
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

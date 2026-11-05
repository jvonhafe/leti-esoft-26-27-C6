#include "../../headers/controllers/TestTypeController.h"

TestTypeController::TestTypeController(TestTypeRepository& repo) 
    : repository(repo), currentTestType(nullptr) {}

TestTypeController::~TestTypeController() {
    delete currentTestType;
}

bool TestTypeController::createTestType(const std::string& internalCode, const std::string& nhsCode, const std::string& description, const std::vector<Parameter>& selectedParameters) {
    try {
        currentTestType = new TestType(internalCode, nhsCode, description, selectedParameters);
        return true;
    } catch (...) {
        return false; // Falhou as validações (ex: código não tem 4 dígitos)
    }
}

bool TestTypeController::saveTestType() {
    if (currentTestType != nullptr) {
        bool success = repository.save(*currentTestType);
        if (success) {
            delete currentTestType; // Limpa após guardar
            currentTestType = nullptr;
        }
        return success;
    }
    return false;
}
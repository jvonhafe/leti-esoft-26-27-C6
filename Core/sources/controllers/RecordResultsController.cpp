#include "../../headers/controllers/RecordResultsController.h"
#include "../../headers/controllers/App.h"
#include <exception>

RecordResultsController::RecordResultsController()
    : testService(App::getInstance()->getTestService()),
      session(App::getInstance()->getUserSession()) {}

RecordResultsController::RecordResultsController(std::shared_ptr<TestService> testService,
                                                 const UserSession& session)
    : testService(std::move(testService)), session(session) {}

bool RecordResultsController::isAuthorized() {
    if (!session.isAuthenticated() || session.role != "Clinical Chemistry Technologist") {
        lastError = "Access denied: only an authenticated Clinical Chemistry Technologist can record test results.";
        return false;
    }
    return true;
}

bool RecordResultsController::identifyTestByBarcode(const std::string& barcode) {
    lastError.clear();
    currentTest.reset();
    currentBarcode.clear();

    if (!isAuthorized()) return false;

    if (barcode.find_first_not_of(" \t") == std::string::npos) {
        lastError = "The sample barcode number cannot be empty.";
        return false;
    }

    auto found = testService->findBySampleBarcode(barcode);
    if (!found.has_value()) {
        lastError = "No test is associated with the barcode '" + barcode + "'.";
        return false;
    }
    if (found->hasResults()) {
        lastError = "Results were already recorded for the test associated with this barcode.";
        return false;
    }
    currentTest = found;
    currentBarcode = barcode;
    return true;
}

const std::optional<Test>& RecordResultsController::getCurrentTest() const {
    return currentTest;
}

std::vector<Parameter> RecordResultsController::getParametersToRecord() const {
    if (!currentTest.has_value()) return {};
    return currentTest->getParameters();
}

bool RecordResultsController::recordResults(const std::vector<ResultEntry>& entries) {
    lastError.clear();

    if (!isAuthorized()) return false;
    if (!currentTest.has_value()) {
        lastError = "No test identified. Identify the test by the sample barcode first.";
        return false;
    }

    try {
        if (!testService->recordResultsByBarcode(currentBarcode, entries)) {
            lastError = "The test associated with the barcode was not found.";
            return false;
        }
        currentTest.reset();
        currentBarcode.clear();
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

std::string RecordResultsController::getLastError() const {
    return lastError;
}

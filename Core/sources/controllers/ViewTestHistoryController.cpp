#include "../../headers/controllers/ViewTestHistoryController.h"
#include "../../headers/controllers/App.h"

ViewTestHistoryController::ViewTestHistoryController()
    : testService(App::getInstance()->getTestService()),
      session(App::getInstance()->getUserSession()) {}

ViewTestHistoryController::ViewTestHistoryController(std::shared_ptr<TestService> testService,
                                                     const UserSession& session)
    : testService(std::move(testService)), session(session) {}

std::vector<Test> ViewTestHistoryController::getClientCompletedTests() {
    lastError.clear();
    if (!session.isAuthenticated() || session.role != "Client") {
        lastError = "Access denied: only an authenticated Client can view test history.";
        return {};
    }
    return testService->getCompletedTestsByClient(session.userId);
}

std::optional<Test> ViewTestHistoryController::getTestDetails(const std::string& internalCode) {
    lastError.clear();
    if (!session.isAuthenticated() || session.role != "Client") {
        lastError = "Access denied: only an authenticated Client can view test details.";
        return std::nullopt;
    }
    auto completed = testService->getCompletedTestsByClient(session.userId);
    for (const auto& t : completed) {
        if (t.getInternalCode() == internalCode) {
            return t;
        }
    }
    lastError = "Completed test not found for the authenticated client.";
    return std::nullopt;
}

std::string ViewTestHistoryController::getLastError() const {
    return lastError;
}

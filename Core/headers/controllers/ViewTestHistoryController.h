#ifndef VIEWTESTHISTORYCONTROLLER_H
#define VIEWTESTHISTORYCONTROLLER_H

#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "../domain/services/TestService.h"
#include "../domain/Test.h"
#include "UserSession.h"

// US31 - As Client, I want to view my test history and corresponding results.
class ViewTestHistoryController {
private:
    std::shared_ptr<TestService> testService;
    UserSession session;
    std::string lastError;

public:
    ViewTestHistoryController();
    ViewTestHistoryController(std::shared_ptr<TestService> testService, const UserSession& session);

    // Returns only completed tests (with Specialist Doctor report) of the authenticated client,
    // sorted by registration date descending (AC31-1, AC31-2).
    std::vector<Test> getClientCompletedTests();
    std::optional<Test> getTestDetails(const std::string& internalCode);
    std::string getLastError() const;
};

#endif // VIEWTESTHISTORYCONTROLLER_H

#ifndef RECORD_RESULTS_CONTROLLER_H
#define RECORD_RESULTS_CONTROLLER_H

#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "UserSession.h"
#include "../domain/Test.h"
#include "../domain/ResultEntry.h"
#include "../domain/services/TestService.h"

// US50 - The Clinical Chemistry Technologist records the results of a test.
// The controller only coordinates the use case: it does not validate the
// results and does not create domain objects (that is the Test's job).
class RecordResultsController {
private:
    std::shared_ptr<TestService> testService;
    UserSession session;
    std::optional<Test> currentTest;
    std::string currentBarcode;
    std::string lastError;

    bool isAuthorized();

public:
    RecordResultsController();
    RecordResultsController(std::shared_ptr<TestService> testService, const UserSession& session);

    // AC50-1: the test is identified by the barcode of one of its samples.
    bool identifyTestByBarcode(const std::string& barcode);

    // Test selected by identifyTestByBarcode (empty if none).
    const std::optional<Test>& getCurrentTest() const;

    // Parameters of the identified test, for which a result must be recorded.
    std::vector<Parameter> getParametersToRecord() const;

    // Records the results of ALL the parameters of the identified test at once.
    bool recordResults(const std::vector<ResultEntry>& entries);

    std::string getLastError() const;
};

#endif // RECORD_RESULTS_CONTROLLER_H

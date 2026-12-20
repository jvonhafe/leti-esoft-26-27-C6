#include "../../headers/controllers/RecordSamplesController.h"
#include "../../headers/controllers/App.h"
#include "../../headers/domain/Sample.h"
#include <stdexcept>

RecordSamplesController::RecordSamplesController() {
    App* app = App::getInstance();
    this->testService = app->getTestService();
    this->barcodeAPI = app->getBarcodeAPI();
}

RecordSamplesController::RecordSamplesController(std::shared_ptr<TestService> testService,
                                                 std::shared_ptr<IBarcodeAPI> barcodeAPI)
    : testService(testService), barcodeAPI(barcodeAPI) {}

std::vector<Test> RecordSamplesController::getTestsAwaitingSamples(const std::string& laboratoryCode) const {
    return testService->getTestsAwaitingSamples(laboratoryCode);
}

bool RecordSamplesController::recordSamples(const std::string& testInternalCode, int sampleCount) {
    lastError.clear();

    if (sampleCount < 1) {
        lastError = "At least one sample must be recorded for a test.";
        return false;
    }

    try {
        std::vector<Sample> samples;
        samples.reserve(static_cast<size_t>(sampleCount));
        for (int i = 0; i < sampleCount; ++i) {
            samples.emplace_back(barcodeAPI->generateBarcode());
        }
        return testService->recordSamples(testInternalCode, samples);
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

std::string RecordSamplesController::getLastError() const {
    return lastError;
}
#ifndef RECORD_SAMPLES_CONTROLLER_H
#define RECORD_SAMPLES_CONTROLLER_H

#include <memory>
#include <string>
#include <vector>
#include "../domain/Test.h"
#include "../domain/services/TestService.h"
#include "../infrastructure/barcode/IBarcodeAPI.h"

class RecordSamplesController {
private:
    std::shared_ptr<TestService> testService;
    std::shared_ptr<IBarcodeAPI> barcodeAPI;
    std::string lastError;

public:
    RecordSamplesController();
    RecordSamplesController(std::shared_ptr<TestService> testService,
                            std::shared_ptr<IBarcodeAPI> barcodeAPI);

    // Returns tests awaiting sample collection in the given laboratory.
    std::vector<Test> getTestsAwaitingSamples(const std::string& laboratoryCode) const;

    // Records `sampleCount` samples (>= 1) all at once for the given test.
    bool recordSamples(const std::string& testInternalCode, int sampleCount);

    std::string getLastError() const;
};

#endif // RECORD_SAMPLES_CONTROLLER_H
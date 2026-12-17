#ifndef REGISTERLABORATORYCONTROLLER_H
#define REGISTERLABORATORYCONTROLLER_H

#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "../domain/services/LaboratoryService.h"
#include "../domain/services/TestTypeService.h"
#include "../domain/ClinicalAnalysisLaboratory.h"

// US14 - Register a clinical analysis laboratory.
class RegisterLaboratoryController {
private:
    std::shared_ptr<LaboratoryService> labService;
    std::shared_ptr<TestTypeService> testTypeService;
    std::optional<ClinicalAnalysisLaboratory> currentLaboratory;
    std::string lastError;

public:
    RegisterLaboratoryController();
    RegisterLaboratoryController(std::shared_ptr<LaboratoryService> labService,
                                 std::shared_ptr<TestTypeService> testTypeService);

    std::vector<TestType> getTestTypes() const;

    bool createLaboratory(const std::string& code,
                          const std::string& name,
                          const std::string& address,
                          const std::string& phoneNumber,
                          const std::string& tin,
                          const std::vector<TestType>& selectedTestTypes);

    bool saveLaboratory();

    const std::optional<ClinicalAnalysisLaboratory>& getCurrentLaboratory() const;
    std::string getLastError() const;
};

#endif // REGISTERLABORATORYCONTROLLER_H

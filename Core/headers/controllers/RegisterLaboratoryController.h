#ifndef REGISTERLABORATORYCONTROLLER_H
#define REGISTERLABORATORYCONTROLLER_H

#include <memory>
#include <optional>
#include <string>
#include "../domain/services/LaboratoryService.h"
#include "../domain/ClinicalAnalysisLaboratory.h"

// US14 - Register a clinical analysis laboratory.
class RegisterLaboratoryController {
private:
    std::shared_ptr<LaboratoryService> labService;
    std::optional<ClinicalAnalysisLaboratory> currentLaboratory;
    std::string lastError;

public:
    RegisterLaboratoryController();
    RegisterLaboratoryController(std::shared_ptr<LaboratoryService> labService);

    bool createLaboratory(const std::string& code,
                          const std::string& address,
                          const std::string& phoneNumber,
                          const std::string& emailAddress,
                          const std::string& openingHour,
                          const std::string& closingHour);

    bool saveLaboratory();

    const std::optional<ClinicalAnalysisLaboratory>& getCurrentLaboratory() const;
    std::string getLastError() const;
};

#endif // REGISTERLABORATORYCONTROLLER_H

#ifndef REGISTERTESTCONTROLLER_H
#define REGISTERTESTCONTROLLER_H

#include <memory>
#include <string>
#include <vector>
#include <optional>
#include "../domain/services/TestService.h"
#include "../domain/services/LaboratoryService.h"
#include "../domain/services/ClientService.h"
#include "../domain/services/TestTypeService.h"
#include "../domain/Test.h"

class RegisterTestController {
private:
    std::shared_ptr<TestService> testService;
    std::shared_ptr<LaboratoryService> labService;
    std::shared_ptr<ClientService> clientService;
    std::shared_ptr<TestTypeService> testTypeService;

    std::optional<Test> currentTest;
    std::string lastError;

public:
    RegisterTestController();
    RegisterTestController(std::shared_ptr<TestService> testService,
                           std::shared_ptr<LaboratoryService> labService,
                           std::shared_ptr<ClientService> clientService,
                           std::shared_ptr<TestTypeService> testTypeService);
    ~RegisterTestController() = default;

    std::vector<ClinicalAnalysisLaboratory> getLaboratories() const;
    std::optional<Client> getClientByTin(const std::string& tin) const;
    std::optional<Client> getClientByCitizenCardNumber(const std::string& citizenCardNumber) const;
    std::vector<TestType> getTestTypes() const;

    bool createTest(const std::string& nhsCode,
                    const Client& client,
                    const ClinicalAnalysisLaboratory& laboratory,
                    const TestType& testType,
                    const std::vector<Parameter>& selectedParameters);

    bool saveTest();
    std::string getLastError() const;
    const Test* getCurrentTest() const;
};

#endif // REGISTERTESTCONTROLLER_H
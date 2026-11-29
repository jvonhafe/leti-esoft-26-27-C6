#ifndef REGISTERTESTCONTROLLER_H
#define REGISTERTESTCONTROLLER_H

#include <string>
#include <vector>
#include <optional>
#include "../domain/ITestRepository.h"
#include "../domain/ILaboratoryRepository.h"
#include "../domain/IClientRepository.h"
#include "../domain/ITestTypeRepository.h"
#include "../domain/Test.h"

class RegisterTestController {
private:
    ITestRepository& testRepo;
    ILaboratoryRepository& labRepo;
    IClientRepository& clientRepo;
    ITestTypeRepository& testTypeRepo;

    std::optional<Test> currentTest;
    std::string lastError;

public:
    RegisterTestController(ITestRepository& testRepo,
                           ILaboratoryRepository& labRepo,
                           IClientRepository& clientRepo,
                           ITestTypeRepository& testTypeRepo);
    ~RegisterTestController();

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
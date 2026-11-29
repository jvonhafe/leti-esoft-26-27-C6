#ifndef CLINICALANALYSISLABORATORY_H
#define CLINICALANALYSISLABORATORY_H

#include <string>
#include <vector>
#include "TestType.h"

class ClinicalAnalysisLaboratory {
private:
    std::string code;        // Exatamente 5 caracteres alfanuméricos (AC14-1)
    std::string name;
    std::string address;
    std::string phoneNumber;
    std::string tin;
    std::vector<TestType> supportedTestTypes;

public:
    static void validateCode(const std::string& code);
    static void validateName(const std::string& name);
    static void validateAddress(const std::string& address);
    static void validatePhoneNumber(const std::string& phoneNumber);
    static void validateTin(const std::string& tin);

    ClinicalAnalysisLaboratory(const std::string& code,
                               const std::string& name,
                               const std::string& address,
                               const std::string& phoneNumber,
                               const std::string& tin,
                               const std::vector<TestType>& supportedTestTypes = {});

    std::string getCode() const;
    std::string getName() const;
    std::string getAddress() const;
    std::string getPhoneNumber() const;
    std::string getTin() const;
    std::vector<TestType> getSupportedTestTypes() const;
};

#endif // CLINICALANALYSISLABORATORY_H
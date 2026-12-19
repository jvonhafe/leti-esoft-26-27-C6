#ifndef CLINICALANALYSISLABORATORY_H
#define CLINICALANALYSISLABORATORY_H

#include <string>

class ClinicalAnalysisLaboratory {
private:
    std::string code;        // Exatamente 5 caracteres alfanuméricos (AC14-1)
    std::string address;
    std::string phoneNumber;
    std::string emailAddress;
    std::string openingHour;
    std::string closingHour;

public:
    static void validateCode(const std::string& code);
    static void validateAddress(const std::string& address);
    static void validatePhoneNumber(const std::string& phoneNumber);
    static void validateEmailAddress(const std::string& emailAddress);
    static void validateHour(const std::string& hour, const std::string& fieldName);
    static void validateHours(const std::string& openingHour, const std::string& closingHour);

    ClinicalAnalysisLaboratory(const std::string& code,
                               const std::string& address,
                               const std::string& phoneNumber,
                               const std::string& emailAddress,
                               const std::string& openingHour,
                               const std::string& closingHour);

    std::string getCode() const;
    std::string getAddress() const;
    std::string getPhoneNumber() const;
    std::string getEmailAddress() const;
    std::string getOpeningHour() const;
    std::string getClosingHour() const;
};

#endif // CLINICALANALYSISLABORATORY_H
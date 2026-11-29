#include "../../headers/domain/ClinicalAnalysisLaboratory.h"
#include <stdexcept>
#include <cctype>

void ClinicalAnalysisLaboratory::validateCode(const std::string& code) {
    if (code.length() != 5) {
        throw std::invalid_argument("Laboratory code must have exactly 5 alphanumeric characters.");
    }
    for (char c : code) {
        if (!std::isalnum(static_cast<unsigned char>(c))) {
            throw std::invalid_argument("Laboratory code must contain only alphanumeric characters.");
        }
    }
}

void ClinicalAnalysisLaboratory::validateName(const std::string& name) {
    if (name.find_first_not_of(" \t") == std::string::npos || name.length() > 20) {
        throw std::invalid_argument("Laboratory name must be between 1 and 20 characters.");
    }
}

void ClinicalAnalysisLaboratory::validateAddress(const std::string& address) {
    if (address.find_first_not_of(" \t") == std::string::npos || address.length() > 30) {
        throw std::invalid_argument("Laboratory address must be between 1 and 30 characters.");
    }
}

void ClinicalAnalysisLaboratory::validatePhoneNumber(const std::string& phoneNumber) {
    if (phoneNumber.length() != 11 && phoneNumber.length() != 9) {
        throw std::invalid_argument("Phone number must have 9 or 11 digits.");
    }
    for (char c : phoneNumber) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            throw std::invalid_argument("Phone number must contain only digits.");
        }
    }
}

void ClinicalAnalysisLaboratory::validateTin(const std::string& tin) {
    if (tin.length() != 10 && tin.length() != 9) {
        throw std::invalid_argument("TIN must have 9 or 10 digits.");
    }
    for (char c : tin) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            throw std::invalid_argument("TIN must contain only digits.");
        }
    }
}

ClinicalAnalysisLaboratory::ClinicalAnalysisLaboratory(const std::string& code,
                                                       const std::string& name,
                                                       const std::string& address,
                                                       const std::string& phoneNumber,
                                                       const std::string& tin,
                                                       const std::vector<TestType>& supportedTestTypes)
    : code(code),
      name(name),
      address(address),
      phoneNumber(phoneNumber),
      tin(tin),
      supportedTestTypes(supportedTestTypes) {
    validateCode(code);
    validateName(name);
    validateAddress(address);
    validatePhoneNumber(phoneNumber);
    validateTin(tin);
}

std::string ClinicalAnalysisLaboratory::getCode() const { return code; }
std::string ClinicalAnalysisLaboratory::getName() const { return name; }
std::string ClinicalAnalysisLaboratory::getAddress() const { return address; }
std::string ClinicalAnalysisLaboratory::getPhoneNumber() const { return phoneNumber; }
std::string ClinicalAnalysisLaboratory::getTin() const { return tin; }
std::vector<TestType> ClinicalAnalysisLaboratory::getSupportedTestTypes() const { return supportedTestTypes; }
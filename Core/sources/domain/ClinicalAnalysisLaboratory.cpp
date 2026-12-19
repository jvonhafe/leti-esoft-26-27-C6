#include "../../headers/domain/ClinicalAnalysisLaboratory.h"
#include <stdexcept>
#include <cctype>

void ClinicalAnalysisLaboratory::validateCode(const std::string& code) {
    if (code.length() != 5) {
        throw std::invalid_argument("Laboratory code must have exactly 5 alphanumeric characters.");
    }
    for (char c : code) {
        bool isAsciiAlphaNum = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
        if (!isAsciiAlphaNum) {
            throw std::invalid_argument("Laboratory code must contain only letters (A-Z, a-z) and digits (0-9).");
        }
    }
}

void ClinicalAnalysisLaboratory::validateAddress(const std::string& address) {
    if (address.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument("Laboratory address is mandatory.");
    }
}

void ClinicalAnalysisLaboratory::validatePhoneNumber(const std::string& phoneNumber) {
    if (phoneNumber.empty() || phoneNumber.length() > 15) {
        throw std::invalid_argument("Phone number must contain between 1 and 15 digits.");
    }
    for (char c : phoneNumber) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            throw std::invalid_argument("Phone number must contain only digits.");
        }
    }
}

void ClinicalAnalysisLaboratory::validateEmailAddress(const std::string& emailAddress) {
    size_t atPos = emailAddress.find('@');
    if (emailAddress.empty() || atPos == std::string::npos || atPos == 0 ||
        emailAddress.find('.', atPos) == std::string::npos ||
        emailAddress.back() == '.' ||
        emailAddress.find(' ') != std::string::npos) {
        throw std::invalid_argument("Invalid e-mail address format.");
        }
}

void ClinicalAnalysisLaboratory::validateHour(const std::string& hour, const std::string& fieldName) {
    if (hour.length() != 5 || hour[2] != ':' ||
        !std::isdigit(static_cast<unsigned char>(hour[0])) ||
        !std::isdigit(static_cast<unsigned char>(hour[1])) ||
        !std::isdigit(static_cast<unsigned char>(hour[3])) ||
        !std::isdigit(static_cast<unsigned char>(hour[4]))) {
        throw std::invalid_argument(fieldName + " must follow the 24-hour HH:mm format (e.g., 08:30).");
        }
    int hh = std::stoi(hour.substr(0, 2));
    int mm = std::stoi(hour.substr(3, 2));
    if (hh < 0 || hh > 23 || mm < 0 || mm > 59) {
        throw std::invalid_argument(fieldName + " must be a valid 24-hour time between 00:00 and 23:59.");
    }
}

void ClinicalAnalysisLaboratory::validateHours(const std::string& openingHour, const std::string& closingHour) {
    validateHour(openingHour, "Opening hour");
    validateHour(closingHour, "Closing hour");
    if (closingHour <= openingHour) {
        throw std::invalid_argument("Closing hour must be strictly later than opening hour.");
    }
}


ClinicalAnalysisLaboratory::ClinicalAnalysisLaboratory(const std::string& code,
                                                       const std::string& address,
                                                       const std::string& phoneNumber,
                                                       const std::string& emailAddress,
                                                       const std::string& openingHour,
                                                       const std::string& closingHour)
    : code(code),
      address(address),
      phoneNumber(phoneNumber),
      emailAddress(emailAddress),
      openingHour(openingHour),
      closingHour(closingHour) {
    validateCode(code);
    validateAddress(address);
    validatePhoneNumber(phoneNumber);
    validateEmailAddress(emailAddress);
    validateHours(openingHour, closingHour);
}

std::string ClinicalAnalysisLaboratory::getCode() const { return code; }
std::string ClinicalAnalysisLaboratory::getAddress() const { return address; }
std::string ClinicalAnalysisLaboratory::getPhoneNumber() const { return phoneNumber; }
std::string ClinicalAnalysisLaboratory::getEmailAddress() const { return emailAddress; }
std::string ClinicalAnalysisLaboratory::getOpeningHour() const { return openingHour; }
std::string ClinicalAnalysisLaboratory::getClosingHour() const { return closingHour; }
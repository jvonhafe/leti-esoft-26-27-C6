#include "../../headers/domain/Client.h"
#include <stdexcept>
#include <cctype>

static bool isAllDigits(const std::string& s) {
    for (char c : s) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

void Client::validateCitizenCardNumber(const std::string& cc) {
    if ((cc.length() != 16 && cc.length() != 8) || !isAllDigits(cc)) {
        throw std::invalid_argument("Citizen Card Number must have 8 or 16 digits.");
    }
}

void Client::validateNhsNumber(const std::string& nhs) {
    if ((nhs.length() != 10 && nhs.length() != 9) || !isAllDigits(nhs)) {
        throw std::invalid_argument("NHS Number must have 9 or 10 digits.");
    }
}

void Client::validateTin(const std::string& tin) {
    if ((tin.length() != 10 && tin.length() != 9) || !isAllDigits(tin)) {
        throw std::invalid_argument("TIN must have 9 or 10 digits.");
    }
}

void Client::validateBirthDate(const std::string& birthDate) {
    if (birthDate.empty()) {
        throw std::invalid_argument("Birth date is mandatory.");
    }
}

void Client::validateSex(const std::string& sex) {
    if (!sex.empty() && sex != "Male" && sex != "Female" && sex != "Other") {
        throw std::invalid_argument("Sex, when provided, must be Male, Female, or Other.");
    }
}

void Client::validatePhoneNumber(const std::string& phone) {
    if ((phone.length() != 11 && phone.length() != 9) || !isAllDigits(phone)) {
        throw std::invalid_argument("Phone number must have 9 or 11 digits.");
    }
}

void Client::validateEmail(const std::string& email) {
    if (email.empty() || email.find('@') == std::string::npos || email.find('.') == std::string::npos) {
        throw std::invalid_argument("Invalid e-mail address.");
    }
}

void Client::validateName(const std::string& name) {
    if (name.empty() || name.length() > 35) {
        throw std::invalid_argument("Client name must be between 1 and 35 characters.");
    }
}

Client::Client(const std::string& citizenCardNumber,
               const std::string& nhsNumber,
               const std::string& tin,
               const std::string& birthDate,
               const std::string& phoneNumber,
               const std::string& email,
               const std::string& name,
               const std::string& sex)
    : citizenCardNumber(citizenCardNumber),
      nhsNumber(nhsNumber),
      tin(tin),
      birthDate(birthDate),
      sex(sex),
      phoneNumber(phoneNumber),
      email(email),
      name(name) {
    validateCitizenCardNumber(citizenCardNumber);
    validateNhsNumber(nhsNumber);
    validateTin(tin);
    validateBirthDate(birthDate);
    validateSex(sex);
    validatePhoneNumber(phoneNumber);
    validateEmail(email);
    validateName(name);
}

std::string Client::getCitizenCardNumber() const { return citizenCardNumber; }
std::string Client::getNhsNumber() const { return nhsNumber; }
std::string Client::getTin() const { return tin; }
std::string Client::getBirthDate() const { return birthDate; }
std::string Client::getSex() const { return sex; }
std::string Client::getPhoneNumber() const { return phoneNumber; }
std::string Client::getEmail() const { return email; }
std::string Client::getName() const { return name; }
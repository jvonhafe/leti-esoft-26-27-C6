#include "../../headers/domain/Client.h"
#include <stdexcept>
#include <cctype>
#include <ctime>

static bool isAllDigits(const std::string& s) {
    for (char c : s) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

void Client::validateCitizenCardNumber(const std::string& cc) {
    if (cc.empty() || !isAllDigits(cc)) {
        throw std::invalid_argument("Citizen Card Number is mandatory and must contain only digits.");
    }
}

void Client::validateNhsNumber(const std::string& nhs) {
    if (nhs.empty() || !isAllDigits(nhs)) {
        throw std::invalid_argument("NHS Number is mandatory and must contain only digits.");
    }
}

void Client::validateTin(const std::string& tin) {
    if (tin.empty() || !isAllDigits(tin)) {
        throw std::invalid_argument("TIN is mandatory and must contain only digits.");
    }
}

// Parses YYYY-MM-DD or DD/MM/YYYY. Returns false if the text does not follow either format.
static bool parseDate(const std::string& text, int& year, int& month, int& day) {
    if (text.length() != 10) return false;
    std::string y, m, d;
    if (text[4] == '-' && text[7] == '-') {
        y = text.substr(0, 4); m = text.substr(5, 2); d = text.substr(8, 2);
    } else if (text[2] == '/' && text[5] == '/') {
        d = text.substr(0, 2); m = text.substr(3, 2); y = text.substr(6, 4);
    } else {
        return false;
    }
    if (!isAllDigits(y) || !isAllDigits(m) || !isAllDigits(d)) return false;
    year = std::stoi(y); month = std::stoi(m); day = std::stoi(d);
    return true;
}

static bool isRealDate(int year, int month, int day) {
    if (year < 1900 || month < 1 || month > 12 || day < 1) return false;
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    int maxDay = days[month - 1] + ((month == 2 && leap) ? 1 : 0);
    return day <= maxDay;
}

void Client::validateBirthDate(const std::string& birthDate) {
    if (birthDate.empty()) {
        throw std::invalid_argument("Birth date is mandatory.");
    }
    int year = 0, month = 0, day = 0;
    if (!parseDate(birthDate, year, month, day) || !isRealDate(year, month, day)) {
        throw std::invalid_argument("Birth date must be a real date in the format YYYY-MM-DD or DD/MM/YYYY.");
    }
    std::time_t now = std::time(nullptr);
    std::tm* today = std::localtime(&now);
    int todayKey = (today->tm_year + 1900) * 10000 + (today->tm_mon + 1) * 100 + today->tm_mday;
    if (year * 10000 + month * 100 + day > todayKey) {
        throw std::invalid_argument("Birth date cannot be in the future.");
    }
}

void Client::validateSex(const std::string& sex) {
    if (!sex.empty() && sex != "Male" && sex != "Female" && sex != "Prefer not to say") {
        throw std::invalid_argument("Sex, when provided, must be Male, Female, or Prefer not to say.");
    }
}

void Client::validatePhoneNumber(const std::string& phone) {
    if (phone.empty() || phone.length() > 15 || !isAllDigits(phone)) {
        throw std::invalid_argument("Phone number is mandatory, must contain only digits, and have at most 15 digits.");
    }
}

void Client::validateEmail(const std::string& email) {
    size_t at = email.find('@');
    if (email.empty() || at == std::string::npos || at == 0 ||
        email.find('.', at) == std::string::npos || email.find(' ') != std::string::npos) {
        throw std::invalid_argument("Invalid e-mail address.");
    }
}

void Client::validateName(const std::string& name) {
    if (name.find_first_not_of(" \t") == std::string::npos || name.length() > 35) {
        throw std::invalid_argument("Client name is mandatory and must have at most 35 characters.");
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
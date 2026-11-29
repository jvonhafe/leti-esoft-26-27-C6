#include "../../headers/domain/Employee.h"
#include <cctype>

Employee::Employee(int id, const std::string& role, const std::string& name,
                   const std::string& phoneNumber, const std::string& email)
    : id(id) {

    validateRole(role);
    validateName(name);
    validatePhoneNumber(phoneNumber);
    validateEmail(email);

    this->role = role;
    this->name = name;
    this->phoneNumber = phoneNumber;
    this->email = email;
}

void Employee::validateStringNotEmpty(const std::string& str, const std::string& fieldName) {
    if (str.empty()) {
        throw std::invalid_argument(fieldName + " cannot be empty.");
    }
}

void Employee::validateRole(const std::string& role) {
    validateStringNotEmpty(role, "Role");

    //cargos
    std::vector<std::string> validRoles = {
        "Receptionist",
        "Medical Lab Technician",
        "Nurse",
        "Specialist Doctor",
        "Clinical Chemistry Technologist"
    };

    bool isValid = false;
    for (const auto& validRole : validRoles) {
        if (role == validRole) {
            isValid = true;
            break;
        }
    }

    if (!isValid) {
        throw std::invalid_argument("Invalid Role. Must be a recognized function (e.g., Receptionist, Nurse, Specialist Doctor).");
    }
}

void Employee::validateName(const std::string& name) {
    validateStringNotEmpty(name, "Name");
    for (char c : name) {
        if (!std::isalpha(c) && !std::isspace(c)) {
            throw std::invalid_argument("Name must contain only letters and spaces.");
        }
    }
}

void Employee::validatePhoneNumber(const std::string& phone) {
    validateStringNotEmpty(phone, "Phone Number");
    if (phone.length() != 9 && phone.length() != 11) {
        throw std::invalid_argument("Phone Number must have 9 or 11 digits.");
    }
    for (char c : phone) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            throw std::invalid_argument("Phone Number must contain only digits.");
        }
    }
}

void Employee::validateEmail(const std::string& email) {
    validateStringNotEmpty(email, "E-mail");

    size_t atPos = email.find('@');
    if (atPos == std::string::npos || email.find('.', atPos) == std::string::npos) {
        throw std::invalid_argument("Invalid E-mail format. Must contain '@' and a domain (e.g., example@domain.com).");
    }
}

int Employee::getId() const { return id; }
std::string Employee::getRole() const { return role; }
std::string Employee::getName() const { return name; }
std::string Employee::getPhoneNumber() const { return phoneNumber; }
std::string Employee::getEmail() const { return email; }
#include "../../headers/domain/SpecialistDoctor.h"
#include <cctype>
#include <stdexcept>

void SpecialistDoctor::validateDoctorIndexNumber(const std::string& doctorIndexNumber) {
    if (doctorIndexNumber.length() != 5) {
        throw std::invalid_argument("Doctor Index Number must consist of exactly 5 digits.");
    }
    for (unsigned char c : doctorIndexNumber) {
        if (!std::isdigit(c)) {
            throw std::invalid_argument("Doctor Index Number must contain only digits.");
        }
    }
}

SpecialistDoctor::SpecialistDoctor(int id, const std::string& role, const std::string& name,
                                   const std::string& phoneNumber, const std::string& email,
                                   const std::string& doctorIndexNumber)
    : Employee(id, role, name, phoneNumber, email) {
    validateDoctorIndexNumber(doctorIndexNumber);
    this->doctorIndexNumber = doctorIndexNumber;
}

std::string SpecialistDoctor::getDoctorIndexNumber() const { return doctorIndexNumber; }

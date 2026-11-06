#include "../../headers/domain/SpecialistDoctor.h"

SpecialistDoctor::SpecialistDoctor(int id, const std::string& role, const std::string& name, 
                                   const std::string& phoneNumber, const std::string& email, 
                                   const std::string& doctorIndexNumber)
    : Employee(id, role, name, phoneNumber, email) { // Chama o construtor da classe base
    
    // AC12-5: O Doctor Index Number também não pode ser vazio
    if (doctorIndexNumber.empty()) {
        throw std::invalid_argument("Doctor Index Number cannot be empty for a Specialist Doctor.");
    }
    this->doctorIndexNumber = doctorIndexNumber;
}

std::string SpecialistDoctor::getDoctorIndexNumber() const { return doctorIndexNumber; }
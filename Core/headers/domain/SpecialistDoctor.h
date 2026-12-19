#ifndef SPECIALISTDOCTOR_H
#define SPECIALISTDOCTOR_H

#include "Employee.h"

class SpecialistDoctor : public Employee {
private:
    std::string doctorIndexNumber;

public:
    SpecialistDoctor(int id, const std::string& role, const std::string& name, 
                     const std::string& phoneNumber, const std::string& email, 
                     const std::string& doctorIndexNumber);

    std::string getDoctorIndexNumber() const;

    static void validateDoctorIndexNumber(const std::string& doctorIndexNumber);

};

#endif // SPECIALISTDOCTOR_H
#include <gtest/gtest.h>
#include "../../Core/headers/domain/Employee.h"
#include "../../Core/headers/domain/SpecialistDoctor.h"

TEST(EmployeeTest, ValidEmployeeCreation) {
    EXPECT_NO_THROW(Employee(1, "Nurse", "Joana Silva", "912345678", "joana@clinic.com"));
    EXPECT_NO_THROW(SpecialistDoctor(2, "Specialist Doctor", "Rui Silva", "912345679", "rui@clinic.com", "DOC12345"));
}

TEST(EmployeeTest, InvalidRoleThrowsException) {
    EXPECT_THROW(Employee(1, "Janitor", "Joao", "912345678", "joao@clinic.com"), std::invalid_argument);
}

TEST(EmployeeTest, InvalidNameThrowsException) {
    EXPECT_THROW(Employee(1, "Nurse", "Joana123", "912345678", "joana@clinic.com"), std::invalid_argument);
}

TEST(EmployeeTest, InvalidPhoneNumberThrowsException) {
    EXPECT_THROW(Employee(1, "Nurse", "Joana", "91234", "joana@clinic.com"), std::invalid_argument); // Menos de 9 dígitos
    EXPECT_THROW(Employee(1, "Nurse", "Joana", "91234567A", "joana@clinic.com"), std::invalid_argument); // Tem letras
}

TEST(EmployeeTest, InvalidEmailThrowsException) {
    EXPECT_THROW(Employee(1, "Nurse", "Joana", "912345678", "joanaclinic.com"), std::invalid_argument); // Faltam @ e domínio
}
#include <gtest/gtest.h>
#include "../../Core/headers/domain/Employee.h"
#include "../../Core/headers/domain/SpecialistDoctor.h"
#include "../../Core/headers/domain/InMemoryEmployeeRepository.h"
#include "../../Core/headers/controllers/EmployeeController.h"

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
    EXPECT_THROW(Employee(1, "Nurse", "Joana", "91234", "joana@clinic.com"), std::invalid_argument);
    EXPECT_THROW(Employee(1, "Nurse", "Joana", "9123456789", "joana@clinic.com"), std::invalid_argument); // Menos de 9 dígitos
    EXPECT_THROW(Employee(1, "Nurse", "Joana", "91234567A", "joana@clinic.com"), std::invalid_argument);
    EXPECT_NO_THROW(Employee(1, "Nurse", "Joana", "00441234567", "joana@clinic.com")); // Tem letras
}

TEST(EmployeeTest, InvalidEmailThrowsException) {
    EXPECT_THROW(Employee(1, "Nurse", "Joana", "912345678", "joanaclinic.com"), std::invalid_argument); // Faltam @ e domínio
}

// ---------- Repository as Creator ----------

TEST(EmployeeRepositoryTest, CreatesEmployeeWithGeneratedIdWithoutStoringIt) {
    InMemoryEmployeeRepository repo;
    auto emp = repo.createEmployee("Receptionist", "Ana Costa", "912345678", "ana@clinic.com");
    EXPECT_EQ(emp->getId(), 1);
    EXPECT_TRUE(repo.getEmployees().empty());   // only stored by save()
}

TEST(EmployeeRepositoryTest, CreatesSpecialistDoctor) {
    InMemoryEmployeeRepository repo;
    auto emp = repo.createSpecialistDoctor("Specialist Doctor", "Rui Silva", "912345679", "rui@clinic.com", "DOC12345");
    auto doctor = std::dynamic_pointer_cast<SpecialistDoctor>(emp);
    ASSERT_NE(doctor, nullptr);
    EXPECT_EQ(doctor->getDoctorIndexNumber(), "DOC12345");
}

TEST(EmployeeRepositoryTest, IdsAreSequential) {
    InMemoryEmployeeRepository repo;
    ASSERT_TRUE(repo.save(repo.createEmployee("Receptionist", "Ana Costa", "912345678", "ana@clinic.com")));
    auto second = repo.createEmployee("Nurse", "Joana Silva", "912345670", "joana@clinic.com");
    EXPECT_EQ(second->getId(), 2);
}

TEST(EmployeeRepositoryTest, RejectsDuplicatePhoneOrEmail) {
    InMemoryEmployeeRepository repo;
    ASSERT_TRUE(repo.save(repo.createEmployee("Receptionist", "Ana Costa", "912345678", "ana@clinic.com")));

    EXPECT_FALSE(repo.save(repo.createEmployee("Nurse", "Joana Silva", "912345678", "other@clinic.com")));
    EXPECT_FALSE(repo.save(repo.createEmployee("Nurse", "Joana Silva", "912345670", "ana@clinic.com")));
    EXPECT_EQ(repo.getEmployees().size(), 1u);
}

TEST(EmployeeRepositoryTest, FiltersEmployeesByRole) {
    InMemoryEmployeeRepository repo;
    ASSERT_TRUE(repo.save(repo.createEmployee("Receptionist", "Ana Costa", "912345678", "ana@clinic.com")));
    ASSERT_TRUE(repo.save(repo.createEmployee("Nurse", "Joana Silva", "912345670", "joana@clinic.com")));

    EXPECT_EQ(repo.getEmployeesByRole("Nurse").size(), 1u);
    EXPECT_TRUE(repo.getEmployeesByRole("Specialist Doctor").empty());
}

// ---------- Controller (US12 / US13 flow) ----------

TEST(EmployeeControllerTest, CreatesAndSavesEmployee) {
    InMemoryEmployeeRepository repo;
    EmployeeController controller(repo);

    ASSERT_TRUE(controller.createEmployee("Receptionist", "Ana Costa", "912345678", "ana@clinic.com"));
    EXPECT_TRUE(controller.saveEmployee());
    EXPECT_EQ(controller.getEmployeesByRole("Receptionist").size(), 1u);
}

TEST(EmployeeControllerTest, CreatesAndSavesSpecialistDoctor) {
    InMemoryEmployeeRepository repo;
    EmployeeController controller(repo);

    ASSERT_TRUE(controller.createSpecialistDoctor("Specialist Doctor", "Rui Silva", "912345679", "rui@clinic.com", "DOC12345"));
    EXPECT_TRUE(controller.saveEmployee());
    EXPECT_EQ(controller.getEmployeesByRole("Specialist Doctor").size(), 1u);
}

TEST(EmployeeControllerTest, InvalidDataIsReportedAndNothingIsSaved) {
    InMemoryEmployeeRepository repo;
    EmployeeController controller(repo);

    EXPECT_FALSE(controller.createEmployee("Janitor", "Ana Costa", "912345678", "ana@clinic.com"));
    EXPECT_FALSE(controller.getLastError().empty());
    EXPECT_FALSE(controller.saveEmployee());
    EXPECT_TRUE(repo.getEmployees().empty());
}

TEST(EmployeeControllerTest, DuplicateEmailIsReportedOnSave) {
    InMemoryEmployeeRepository repo;
    EmployeeController first(repo);
    ASSERT_TRUE(first.createEmployee("Receptionist", "Ana Costa", "912345678", "ana@clinic.com"));
    ASSERT_TRUE(first.saveEmployee());

    EmployeeController second(repo);
    ASSERT_TRUE(second.createEmployee("Nurse", "Joana Silva", "912345670", "ana@clinic.com"));
    EXPECT_FALSE(second.saveEmployee());
    EXPECT_FALSE(second.getLastError().empty());
}

TEST(EmployeeRepositoryTest, ValidatesRole) {
    InMemoryEmployeeRepository repo;
    EXPECT_TRUE(repo.validateRole("Receptionist"));
    EXPECT_FALSE(repo.validateRole("Janitor"));
}

TEST(EmployeeControllerTest, InvalidRoleIsReportedWhenListingEmployees) {
    InMemoryEmployeeRepository repo;
    EmployeeController controller(repo);

    EXPECT_TRUE(controller.getEmployeesByRole("Janitor").empty());
    EXPECT_FALSE(controller.getLastError().empty());
}

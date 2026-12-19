#include <gtest/gtest.h>
#include <memory>
#include "../../Core/headers/domain/Employee.h"
#include "../../Core/headers/domain/SpecialistDoctor.h"
#include "../../Core/headers/domain/InMemoryEmployeeRepository.h"
#include "../../Core/headers/domain/services/EmployeeService.h"
#include "../../Core/headers/controllers/EmployeeController.h"

TEST(EmployeeTest, ValidEmployeeCreation) {
    EXPECT_NO_THROW(Employee(1, "Medical Lab Technician", "Joana Silva", "912345678", "joana@clinic.com"));
    EXPECT_NO_THROW(SpecialistDoctor(2, "Specialist Doctor", "Rui Silva", "912345679", "rui@clinic.com", "12345"));
}

TEST(EmployeeTest, InvalidRoleThrowsException) {
    EXPECT_THROW(Employee(1, "Janitor", "Joao", "912345678", "joao@clinic.com"), std::invalid_argument);
}

TEST(EmployeeTest, InvalidNameThrowsException) {
    EXPECT_THROW(Employee(1, "Medical Lab Technician", "Joana123", "912345678", "joana@clinic.com"), std::invalid_argument);
}

TEST(EmployeeTest, InvalidPhoneNumberThrowsException) {
    EXPECT_THROW(Employee(1, "Medical Lab Technician", "Joana", "1234567890123456", "joana@clinic.com"), std::invalid_argument);
    EXPECT_THROW(Employee(1, "Medical Lab Technician", "Joana", "91234567A", "joana@clinic.com"), std::invalid_argument);
    EXPECT_THROW(Employee(1, "Medical Lab Technician", "Joana", "+351912345678", "joana@clinic.com"), std::invalid_argument);
    EXPECT_NO_THROW(Employee(1, "Medical Lab Technician", "Joana", "004412345678901", "joana@clinic.com"));
}

TEST(EmployeeTest, InvalidEmailThrowsException) {
    EXPECT_THROW(Employee(1, "Medical Lab Technician", "Joana", "912345678", "joanaclinic.com"), std::invalid_argument);
}

// ---------- Service as Creator & Repository ----------

TEST(EmployeeRepositoryTest, CreatesEmployeeWithGeneratedIdWithoutStoringIt) {
    auto repo = std::make_shared<InMemoryEmployeeRepository>();
    EmployeeService service(repo);
    auto emp = service.createEmployee("Receptionist", "Ana Costa", "912345678", "ana@clinic.com");
    EXPECT_EQ(emp->getId(), 1);
    EXPECT_TRUE(repo->getEmployees().empty());
}

TEST(EmployeeRepositoryTest, CreatesSpecialistDoctor) {
    auto repo = std::make_shared<InMemoryEmployeeRepository>();
    EmployeeService service(repo);
    auto emp = service.createSpecialistDoctor("Specialist Doctor", "Rui Silva", "912345679", "rui@clinic.com", "12345");
    auto doctor = std::dynamic_pointer_cast<SpecialistDoctor>(emp);
    ASSERT_NE(doctor, nullptr);
    EXPECT_EQ(doctor->getDoctorIndexNumber(), "12345");
}

TEST(EmployeeRepositoryTest, IdsAreSequential) {
    auto repo = std::make_shared<InMemoryEmployeeRepository>();
    EmployeeService service(repo);
    ASSERT_TRUE(service.save(service.createEmployee("Receptionist", "Ana Costa", "912345678", "ana@clinic.com")));
    auto second = service.createEmployee("Medical Lab Technician", "Joana Silva", "912345670", "joana@clinic.com");
    EXPECT_EQ(second->getId(), 2);
}

TEST(EmployeeRepositoryTest, RejectsDuplicatePhoneOrEmail) {
    InMemoryEmployeeRepository repo;
    ASSERT_TRUE(repo.save(std::make_shared<Employee>(1, "Receptionist", "Ana Costa", "912345678", "ana@clinic.com")));

    EXPECT_FALSE(repo.save(std::make_shared<Employee>(2, "Medical Lab Technician", "Joana Silva", "912345678", "other@clinic.com")));
    EXPECT_FALSE(repo.save(std::make_shared<Employee>(3, "Medical Lab Technician", "Joana Silva", "912345670", "ana@clinic.com")));
    EXPECT_EQ(repo.getEmployees().size(), 1u);
}

TEST(EmployeeRepositoryTest, FiltersEmployeesByRole) {
    InMemoryEmployeeRepository repo;
    ASSERT_TRUE(repo.save(std::make_shared<Employee>(1, "Receptionist", "Ana Costa", "912345678", "ana@clinic.com")));
    ASSERT_TRUE(repo.save(std::make_shared<Employee>(2, "Medical Lab Technician", "Joana Silva", "912345670", "joana@clinic.com")));

    EXPECT_EQ(repo.getEmployeesByRole("Medical Lab Technician").size(), 1u);
    EXPECT_TRUE(repo.getEmployeesByRole("Specialist Doctor").empty());
}

// ---------- Controller (US12 / US13 flow with EmployeeService) ----------

TEST(EmployeeControllerTest, CreatesAndSavesEmployee) {
    auto repo = std::make_shared<InMemoryEmployeeRepository>();
    auto service = std::make_shared<EmployeeService>(repo);
    EmployeeController controller(service);

    ASSERT_TRUE(controller.createEmployee("Receptionist", "Ana Costa", "912345678", "ana@clinic.com"));
    EXPECT_TRUE(controller.saveEmployee());
    EXPECT_EQ(controller.getEmployeesByRole("Receptionist").size(), 1u);
}

TEST(EmployeeControllerTest, CreatesAndSavesSpecialistDoctor) {
    auto repo = std::make_shared<InMemoryEmployeeRepository>();
    auto service = std::make_shared<EmployeeService>(repo);
    EmployeeController controller(service);

    ASSERT_TRUE(controller.createSpecialistDoctor("Specialist Doctor", "Rui Silva", "912345679", "rui@clinic.com", "12345"));
    EXPECT_TRUE(controller.saveEmployee());
    EXPECT_EQ(controller.getEmployeesByRole("Specialist Doctor").size(), 1u);
}

TEST(EmployeeControllerTest, InvalidDataIsReportedAndNothingIsSaved) {
    auto repo = std::make_shared<InMemoryEmployeeRepository>();
    auto service = std::make_shared<EmployeeService>(repo);
    EmployeeController controller(service);

    EXPECT_FALSE(controller.createEmployee("Janitor", "Ana Costa", "912345678", "ana@clinic.com"));
    EXPECT_FALSE(controller.getLastError().empty());
    EXPECT_FALSE(controller.saveEmployee());
    EXPECT_TRUE(repo->getEmployees().empty());
}

TEST(EmployeeControllerTest, DuplicateEmailIsReportedOnSave) {
    auto repo = std::make_shared<InMemoryEmployeeRepository>();
    auto service = std::make_shared<EmployeeService>(repo);
    EmployeeController first(service);
    ASSERT_TRUE(first.createEmployee("Receptionist", "Ana Costa", "912345678", "ana@clinic.com"));
    ASSERT_TRUE(first.saveEmployee());

    EmployeeController second(service);
    ASSERT_TRUE(second.createEmployee("Medical Lab Technician", "Joana Silva", "912345670", "ana@clinic.com"));
    EXPECT_FALSE(second.saveEmployee());
    EXPECT_FALSE(second.getLastError().empty());
}

TEST(EmployeeControllerTest, InvalidRoleIsReportedWhenListingEmployees) {
    auto repo = std::make_shared<InMemoryEmployeeRepository>();
    auto service = std::make_shared<EmployeeService>(repo);
    EmployeeController controller(service);

    EXPECT_TRUE(controller.getEmployeesByRole("Janitor").empty());
    EXPECT_FALSE(controller.getLastError().empty());
}
#ifndef EMPLOYEECONTROLLER_H
#define EMPLOYEECONTROLLER_H

#include <memory>
#include <string>
#include <vector>
#include "../domain/services/EmployeeService.h"
#include "../domain/SpecialistDoctor.h"

// US12 (register an employee) and US13 (view employees by role).
// The controller only coordinates the use cases: the Employee is created by the repository (Creator).
class EmployeeController {
private:
    std::shared_ptr<EmployeeService> service;
    std::shared_ptr<Employee> currentEmployee;
    std::string lastError;

public:
    EmployeeController();
    explicit EmployeeController(std::shared_ptr<EmployeeService> service);

    // Any role except Specialist Doctor.
    bool createEmployee(const std::string& role, const std::string& name,
                        const std::string& phoneNumber, const std::string& email);
    // Specialist Doctor (extra doctor index number).
    bool createSpecialistDoctor(const std::string& role, const std::string& name,
                                const std::string& phoneNumber, const std::string& email,
                                const std::string& doctorIndexNumber);
    bool saveEmployee();

    std::string getLastError() const;
    // Validates the role first; returns an empty list and sets the error if the role is invalid.
    std::vector<std::shared_ptr<Employee>> getEmployeesByRole(const std::string& role);
};

#endif // EMPLOYEECONTROLLER_H

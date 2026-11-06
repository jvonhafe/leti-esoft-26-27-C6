#ifndef EMPLOYEECONTROLLER_H
#define EMPLOYEECONTROLLER_H

#include "../domain/EmployeeRepository.h"
#include "../domain/SpecialistDoctor.h"
#include <string>
#include <vector>

class EmployeeController {
private:
    EmployeeRepository& repository;
    Employee* currentEmployee;
    std::string lastError;

public:
    explicit EmployeeController(EmployeeRepository& repo);
    ~EmployeeController();

    bool createEmployee(const std::string& role, const std::string& name,
                        const std::string& phoneNumber, const std::string& email,
                        const std::string& doctorIndexNumber = "");
    bool saveEmployee();

    std::string getLastError() const;
    std::vector<Employee*> getEmployeesByRole(const std::string& role) const;
};

#endif // EMPLOYEECONTROLLER_H
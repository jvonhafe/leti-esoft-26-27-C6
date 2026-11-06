#ifndef EMPLOYEEREPOSITORY_H
#define EMPLOYEEREPOSITORY_H

#include <vector>
#include <string>
#include "Employee.h"

class EmployeeRepository {
private:
    std::vector<Employee*> employees;

public:
    EmployeeRepository() = default;
    ~EmployeeRepository();

    int generateNextId() const;
    bool save(Employee* employee);

    std::vector<Employee*> getEmployees() const;
    std::vector<Employee*> getEmployeesByRole(const std::string& role) const;
};

#endif // EMPLOYEEREPOSITORY_H
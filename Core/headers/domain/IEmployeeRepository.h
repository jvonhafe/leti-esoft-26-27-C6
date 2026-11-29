#ifndef IEMPLOYEEREPOSITORY_H
#define IEMPLOYEEREPOSITORY_H

#include <vector>
#include <string>
#include "Employee.h"

class IEmployeeRepository {
public:
    virtual ~IEmployeeRepository() = default;

    virtual int generateNextId() const = 0;
    virtual Employee* createEmployee(const std::string& role,
                                     const std::string& name,
                                     const std::string& phoneNumber,
                                     const std::string& email,
                                     const std::string& doctorIndexNumber = "") const = 0;
    virtual bool save(Employee* employee) = 0;
    virtual bool validateRole(const std::string& role) const = 0;

    virtual std::vector<Employee*> getEmployees() const = 0;
    virtual std::vector<Employee*> getEmployeesByRole(const std::string& role) const = 0;
};

#endif // IEMPLOYEEREPOSITORY_H
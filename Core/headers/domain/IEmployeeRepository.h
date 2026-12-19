#ifndef IEMPLOYEEREPOSITORY_H
#define IEMPLOYEEREPOSITORY_H

#include <memory>
#include <string>
#include <vector>
#include "Employee.h"
#include "SpecialistDoctor.h"

// Persistence abstraction for employees (US12, US13).
// Employees are polymorphic (Employee / SpecialistDoctor), so they are handled through shared_ptr.
class IEmployeeRepository {
public:
    virtual ~IEmployeeRepository() = default;

    // Returns false (and stores nothing) if the phone number or the e-mail are already used.
    virtual bool save(const std::shared_ptr<Employee>& employee) = 0;

    // US13: true if the role is one of the recognized roles.
    virtual bool validateRole(const std::string& role) const = 0;

    virtual std::vector<std::shared_ptr<Employee>> getEmployees() const = 0;
    virtual std::vector<std::shared_ptr<Employee>> getEmployeesByRole(const std::string& role) const = 0;
};

#endif // IEMPLOYEEREPOSITORY_H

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

    // Creator (GRASP): the repository creates the Employee objects it will store
    // (and generates their id). Variant for any role ...
    virtual std::shared_ptr<Employee> createEmployee(const std::string& role,
                                                     const std::string& name,
                                                     const std::string& phoneNumber,
                                                     const std::string& email) const = 0;
    // ... and variant for the Specialist Doctor (extra doctor index number).
    virtual std::shared_ptr<Employee> createSpecialistDoctor(const std::string& role,
                                                             const std::string& name,
                                                             const std::string& phoneNumber,
                                                             const std::string& email,
                                                             const std::string& doctorIndexNumber) const = 0;

    // Returns false (and stores nothing) if the phone number or the e-mail are already used.
    virtual bool save(const std::shared_ptr<Employee>& employee) = 0;

    // US13: true if the role is one of the recognized roles.
    virtual bool validateRole(const std::string& role) const = 0;

    virtual std::vector<std::shared_ptr<Employee>> getEmployees() const = 0;
    virtual std::vector<std::shared_ptr<Employee>> getEmployeesByRole(const std::string& role) const = 0;
};

#endif // IEMPLOYEEREPOSITORY_H

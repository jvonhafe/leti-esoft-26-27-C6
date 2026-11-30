#ifndef INMEMORYEMPLOYEEREPOSITORY_H
#define INMEMORYEMPLOYEEREPOSITORY_H

#include "IEmployeeRepository.h"

class InMemoryEmployeeRepository : public IEmployeeRepository {
private:
    std::vector<std::shared_ptr<Employee>> employees;

    int generateNextId() const;
    // The phone number and the e-mail must be unique.
    bool validateUniqueness(const Employee& employee) const;

public:
    std::shared_ptr<Employee> createEmployee(const std::string& role,
                                             const std::string& name,
                                             const std::string& phoneNumber,
                                             const std::string& email) const override;
    std::shared_ptr<Employee> createSpecialistDoctor(const std::string& role,
                                                     const std::string& name,
                                                     const std::string& phoneNumber,
                                                     const std::string& email,
                                                     const std::string& doctorIndexNumber) const override;

    bool save(const std::shared_ptr<Employee>& employee) override;

    bool validateRole(const std::string& role) const override;

    std::vector<std::shared_ptr<Employee>> getEmployees() const override;
    std::vector<std::shared_ptr<Employee>> getEmployeesByRole(const std::string& role) const override;
};

#endif // INMEMORYEMPLOYEEREPOSITORY_H

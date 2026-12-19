#ifndef INMEMORYEMPLOYEEREPOSITORY_H
#define INMEMORYEMPLOYEEREPOSITORY_H

#include "IEmployeeRepository.h"

class InMemoryEmployeeRepository : public IEmployeeRepository {
private:
    std::vector<std::shared_ptr<Employee>> employees;

    // The phone number and the e-mail must be unique.
    bool validateUniqueness(const Employee& employee) const;

public:
    bool save(const std::shared_ptr<Employee>& employee) override;

    bool validateRole(const std::string& role) const override;

    std::vector<std::shared_ptr<Employee>> getEmployees() const override;
    std::vector<std::shared_ptr<Employee>> getEmployeesByRole(const std::string& role) const override;
};

#endif // INMEMORYEMPLOYEEREPOSITORY_H

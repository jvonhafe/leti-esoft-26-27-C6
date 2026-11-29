#ifndef INMEMORYEMPLOYEEREPOSITORY_H
#define INMEMORYEMPLOYEEREPOSITORY_H

#include "IEmployeeRepository.h"
#include "SpecialistDoctor.h"
#include <vector>
#include <string>

class InMemoryEmployeeRepository : public IEmployeeRepository {
private:
    std::vector<Employee*> employees;

public:
    InMemoryEmployeeRepository() = default;
    ~InMemoryEmployeeRepository() override;

    int generateNextId() const override;
    Employee* createEmployee(const std::string& role,
                             const std::string& name,
                             const std::string& phoneNumber,
                             const std::string& email,
                             const std::string& doctorIndexNumber = "") const override;
    bool save(Employee* employee) override;
    bool validateRole(const std::string& role) const override;

    std::vector<Employee*> getEmployees() const override;
    std::vector<Employee*> getEmployeesByRole(const std::string& role) const override;
};

#endif // INMEMORYEMPLOYEEREPOSITORY_H
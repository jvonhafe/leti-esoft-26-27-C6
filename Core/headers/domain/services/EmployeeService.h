#ifndef EMPLOYEESERVICE_H
#define EMPLOYEESERVICE_H

#include <memory>
#include <string>
#include <vector>
#include "../IEmployeeRepository.h"

class EmployeeService {
private:
    std::shared_ptr<IEmployeeRepository> repo;

public:
    explicit EmployeeService(std::shared_ptr<IEmployeeRepository> repo);

    std::shared_ptr<Employee> createEmployee(const std::string& role, const std::string& name,
                                             const std::string& phoneNumber,
                                             const std::string& email) const;
    std::shared_ptr<Employee> createSpecialistDoctor(const std::string& role, const std::string& name,
                                                     const std::string& phoneNumber,
                                                     const std::string& email,
                                                     const std::string& doctorIndexNumber) const;

    bool save(const std::shared_ptr<Employee>& employee);
    bool validateRole(const std::string& role) const;
    std::vector<std::shared_ptr<Employee>> getAll() const;
    std::vector<std::shared_ptr<Employee>> getByRole(const std::string& role) const;
};

#endif // EMPLOYEESERVICE_H

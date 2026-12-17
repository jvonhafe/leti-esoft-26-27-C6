#include "../../../headers/domain/services/EmployeeService.h"

EmployeeService::EmployeeService(std::shared_ptr<IEmployeeRepository> repo)
    : repo(std::move(repo)) {}

std::shared_ptr<Employee> EmployeeService::createEmployee(const std::string& role,
                                                          const std::string& name,
                                                          const std::string& phoneNumber,
                                                          const std::string& email) const {
    int nextId = static_cast<int>(repo->getEmployees().size()) + 1;
    return std::make_shared<Employee>(nextId, role, name, phoneNumber, email);
}

std::shared_ptr<Employee> EmployeeService::createSpecialistDoctor(const std::string& role,
                                                                  const std::string& name,
                                                                  const std::string& phoneNumber,
                                                                  const std::string& email,
                                                                  const std::string& doctorIndexNumber) const {
    int nextId = static_cast<int>(repo->getEmployees().size()) + 1;
    return std::make_shared<SpecialistDoctor>(nextId, role, name, phoneNumber, email, doctorIndexNumber);
}

bool EmployeeService::save(const std::shared_ptr<Employee>& employee) {
    return repo->save(employee);
}

bool EmployeeService::validateRole(const std::string& role) const {
    return repo->validateRole(role);
}

std::vector<std::shared_ptr<Employee>> EmployeeService::getAll() const {
    return repo->getEmployees();
}

std::vector<std::shared_ptr<Employee>> EmployeeService::getByRole(const std::string& role) const {
    return repo->getEmployeesByRole(role);
}

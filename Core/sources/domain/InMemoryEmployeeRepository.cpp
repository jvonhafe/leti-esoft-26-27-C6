#include "../../headers/domain/InMemoryEmployeeRepository.h"
#include <stdexcept>

int InMemoryEmployeeRepository::generateNextId() const {
    return static_cast<int>(employees.size()) + 1;
}

std::shared_ptr<Employee> InMemoryEmployeeRepository::createEmployee(const std::string& role,
                                                                     const std::string& name,
                                                                     const std::string& phoneNumber,
                                                                     const std::string& email) const {
    return std::make_shared<Employee>(generateNextId(), role, name, phoneNumber, email);
}

std::shared_ptr<Employee> InMemoryEmployeeRepository::createSpecialistDoctor(const std::string& role,
                                                                             const std::string& name,
                                                                             const std::string& phoneNumber,
                                                                             const std::string& email,
                                                                             const std::string& doctorIndexNumber) const {
    return std::make_shared<SpecialistDoctor>(generateNextId(), role, name, phoneNumber, email, doctorIndexNumber);
}

bool InMemoryEmployeeRepository::validateUniqueness(const Employee& employee) const {
    for (const auto& existing : employees) {
        if (existing->getPhoneNumber() == employee.getPhoneNumber() ||
            existing->getEmail() == employee.getEmail()) {
            return false;
        }
    }
    return true;
}

bool InMemoryEmployeeRepository::save(const std::shared_ptr<Employee>& employee) {
    if (employee == nullptr || !validateUniqueness(*employee)) {
        return false;
    }
    employees.push_back(employee);
    return true;
}

bool InMemoryEmployeeRepository::validateRole(const std::string& role) const {
    try {
        Employee::validateRole(role);
        return true;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

std::vector<std::shared_ptr<Employee>> InMemoryEmployeeRepository::getEmployees() const {
    return employees;
}

std::vector<std::shared_ptr<Employee>> InMemoryEmployeeRepository::getEmployeesByRole(const std::string& role) const {
    std::vector<std::shared_ptr<Employee>> filteredList;
    for (const auto& emp : employees) {
        if (emp->getRole() == role) {
            filteredList.push_back(emp);
        }
    }
    return filteredList;
}

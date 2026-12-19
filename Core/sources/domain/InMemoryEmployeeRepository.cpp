#include "../../headers/domain/InMemoryEmployeeRepository.h"
#include <stdexcept>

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

#include "../../headers/domain/InMemoryEmployeeRepository.h"
#include <stdexcept>
#include <algorithm>
#include <cctype>

static std::string toLowerStr(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return out;
}

bool InMemoryEmployeeRepository::validateUniqueness(const Employee& employee) const {
    std::string targetEmail = toLowerStr(employee.getEmail());
    for (const auto& existing : employees) {
        if (existing->getPhoneNumber() == employee.getPhoneNumber() ||
            toLowerStr(existing->getEmail()) == targetEmail) {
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
    std::sort(filteredList.begin(), filteredList.end(),
              [](const std::shared_ptr<Employee>& a, const std::shared_ptr<Employee>& b) {
                  return a->getId() < b->getId();
              });
    return filteredList;
}

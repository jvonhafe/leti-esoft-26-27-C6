#include "../../headers/domain/EmployeeRepository.h"

EmployeeRepository::~EmployeeRepository() {
    for (Employee* emp : employees) {
        delete emp;
    }
    employees.clear();
}

int EmployeeRepository::generateNextId() const {
    return employees.size() + 1;
}

bool EmployeeRepository::save(Employee* employee) {
    if (employee == nullptr) return false;

    for (const Employee* existing : employees) {
        if (existing->getPhoneNumber() == employee->getPhoneNumber() ||
            existing->getEmail() == employee->getEmail()) {
            return false;
            }
    }

    employees.push_back(employee);
    return true;
}

std::vector<Employee*> EmployeeRepository::getEmployees() const {
    return employees;
}

std::vector<Employee*> EmployeeRepository::getEmployeesByRole(const std::string& role) const {
    std::vector<Employee*> filteredList;
    for (Employee* emp : employees) {
        if (emp->getRole() == role) {
            filteredList.push_back(emp);
        }
    }
    return filteredList;
}
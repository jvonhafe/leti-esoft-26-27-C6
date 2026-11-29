#include "../../headers/domain/InMemoryEmployeeRepository.h"
#include <stdexcept>

InMemoryEmployeeRepository::~InMemoryEmployeeRepository() {
    for (Employee* emp : employees) {
        delete emp;
    }
    employees.clear();
}

int InMemoryEmployeeRepository::generateNextId() const {
    return static_cast<int>(employees.size()) + 1;
}

Employee* InMemoryEmployeeRepository::createEmployee(const std::string& role,
                                                   const std::string& name,
                                                   const std::string& phoneNumber,
                                                   const std::string& email,
                                                   const std::string& doctorIndexNumber) const {
    int nextId = generateNextId();
    if (role == "Specialist Doctor") {
        return new SpecialistDoctor(nextId, role, name, phoneNumber, email, doctorIndexNumber);
    }
    return new Employee(nextId, role, name, phoneNumber, email);
}

bool InMemoryEmployeeRepository::save(Employee* employee) {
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

bool InMemoryEmployeeRepository::validateRole(const std::string& role) const {
    try {
        Employee::validateRole(role);
        return true;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

std::vector<Employee*> InMemoryEmployeeRepository::getEmployees() const {
    return employees;
}

std::vector<Employee*> InMemoryEmployeeRepository::getEmployeesByRole(const std::string& role) const {
    std::vector<Employee*> filteredList;
    for (Employee* emp : employees) {
        if (emp->getRole() == role) {
            filteredList.push_back(emp);
        }
    }
    return filteredList;
}
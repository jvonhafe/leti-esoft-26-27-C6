#include "../../headers/domain/EmployeeRepository.h"

EmployeeRepository::~EmployeeRepository() {
    for (Employee* emp : employees) {
        delete emp;
    }
    employees.clear();
}

int EmployeeRepository::generateNextId() const {
    // Se a lista estiver vazia, o primeiro ID é 1. Senão, é o tamanho + 1.
    return employees.size() + 1;
}

bool EmployeeRepository::save(Employee* employee) {
    if (employee == nullptr) return false;

    // AC12-4: Garantir que Phone Number e Email são únicos
    for (const Employee* existing : employees) {
        if (existing->getPhoneNumber() == employee->getPhoneNumber() ||
            existing->getEmail() == employee->getEmail()) {
            return false; // Bloqueia a gravação porque o telefone ou email já existe
            }
    }

    employees.push_back(employee);
    return true;
}

std::vector<Employee*> EmployeeRepository::getEmployees() const {
    return employees;
}
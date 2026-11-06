#ifndef EMPLOYEEREPOSITORY_H
#define EMPLOYEEREPOSITORY_H

#include <vector>
#include "Employee.h"

class EmployeeRepository {
private:
    // Guardamos ponteiros porque temos polimorfismo (Employee e SpecialistDoctor)
    std::vector<Employee*> employees;

public:
    EmployeeRepository() = default;
    ~EmployeeRepository();
    
    // AC12-2: Gera o próximo ID sequencial, começando no 1
    int generateNextId() const;
    
    // Retorna false se o email ou telefone já existirem (AC12-4)
    bool save(Employee* employee);
    
    std::vector<Employee*> getEmployees() const;
};

#endif // EMPLOYEEREPOSITORY_H
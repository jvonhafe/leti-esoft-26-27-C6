#include "../../headers/domain/IEmployeeRepository.h"
#include "../../headers/controllers/EmployeeController.h"
#include <stdexcept>

EmployeeController::EmployeeController(IEmployeeRepository& repo)
    : repository(repo), currentEmployee(nullptr), lastError("") {}

EmployeeController::~EmployeeController() {
    delete currentEmployee;
}

bool EmployeeController::createEmployee(const std::string& role, const std::string& name,
                                        const std::string& phoneNumber, const std::string& email,
                                        const std::string& doctorIndexNumber) {
    try {
        int nextId = repository.generateNextId();

        if (role == "Specialist Doctor") {
            currentEmployee = repository.createEmployee(role, name, phoneNumber, email, doctorIndexNumber);        } else {
            currentEmployee = new Employee(nextId, role, name, phoneNumber, email);
        }
        lastError = "";
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool EmployeeController::saveEmployee() {
    if (currentEmployee != nullptr) {
        bool success = repository.save(currentEmployee);
        if (success) {
            currentEmployee = nullptr;
            lastError = "";
        } else {
            lastError = "Phone Number or E-mail already exists in the system!";
        }
        return success;
    }
    lastError = "No employee data to save.";
    return false;
}

std::string EmployeeController::getLastError() const {
    return lastError;
}

std::vector<Employee*> EmployeeController::getEmployeesByRole(const std::string& role) const {
    return repository.getEmployeesByRole(role);
}
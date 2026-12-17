#include "../../headers/controllers/EmployeeController.h"
#include "../../headers/controllers/App.h"
#include <exception>

EmployeeController::EmployeeController()
    : service(App::getInstance()->getEmployeeService()) {}

EmployeeController::EmployeeController(std::shared_ptr<EmployeeService> service)
    : service(std::move(service)) {}

bool EmployeeController::createEmployee(const std::string& role, const std::string& name,
                                        const std::string& phoneNumber, const std::string& email) {
    lastError.clear();
    currentEmployee.reset();
    try {
        currentEmployee = service->createEmployee(role, name, phoneNumber, email);
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool EmployeeController::createSpecialistDoctor(const std::string& role, const std::string& name,
                                                const std::string& phoneNumber, const std::string& email,
                                                const std::string& doctorIndexNumber) {
    lastError.clear();
    currentEmployee.reset();
    try {
        currentEmployee = service->createSpecialistDoctor(role, name, phoneNumber, email, doctorIndexNumber);
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool EmployeeController::saveEmployee() {
    if (currentEmployee == nullptr) {
        lastError = "No employee data to save.";
        return false;
    }
    if (!service->save(currentEmployee)) {
        lastError = "Phone Number or E-mail already exists in the system!";
        return false;
    }
    currentEmployee.reset();
    lastError.clear();
    return true;
}

std::string EmployeeController::getLastError() const {
    return lastError;
}

std::vector<std::shared_ptr<Employee>> EmployeeController::getEmployeesByRole(const std::string& role) {
    if (!service->validateRole(role)) {
        lastError = "Invalid Role. Must be a recognized function (e.g., Receptionist, Nurse, Specialist Doctor).";
        return {};
    }
    lastError.clear();
    return service->getByRole(role);
}

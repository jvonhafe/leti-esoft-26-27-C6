#include <iostream>
#include <string>
#include "../Core/headers/domain/TestTypeRepository.h"
#include "../Core/headers/domain/ParameterRepository.h"
#include "../Core/headers/domain/Parameter.h"
#include "../Core/headers/domain/EmployeeRepository.h"
#include "../Core/headers/domain/Employee.h"
#include "../Core/headers/domain/SpecialistDoctor.h"
#include "../Core/headers/controllers/TestTypeController.h"
#include "../Core/headers/controllers/ParameterController.h"
#include "../Core/headers/controllers/EmployeeController.h"

using namespace std;

void runUS13(EmployeeRepository& empRepo) {
    EmployeeController controller(empRepo);
    string role;

    cout << "\n--- VIEW EMPLOYEES BY ROLE ---" << endl;
    cin.ignore();

    while (true) {
        cout << "Enter Role to filter by (e.g., Receptionist, Nurse, Specialist Doctor): ";
        getline(cin, role);
        try {
            Employee::validateRole(role);
            break;
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }

    vector<Employee*> list = controller.getEmployeesByRole(role);

    if (list.empty()) {
        cout << "\nNo employees found with the role: '" << role << "'." << endl;
    } else {
        cout << "\n--- LIST OF " << role << "S ---" << endl;
        for (Employee* emp : list) {
            cout << "ID: " << emp->getId()
                 << " | Name: " << emp->getName()
                 << " | Phone: " << emp->getPhoneNumber()
                 << " | E-mail: " << emp->getEmail();

            SpecialistDoctor* doctor = dynamic_cast<SpecialistDoctor*>(emp);
            if (doctor != nullptr) {
                cout << " | Doctor Index: " << doctor->getDoctorIndexNumber();
            }
            cout << endl;
        }
    }
}

void runUS12(EmployeeRepository& empRepo) {
    EmployeeController controller(empRepo);
    string role, name, phone, email, doctorIndexNumber;

    cout << "\n--- REGISTER AN EMPLOYEE ---" << endl;

    cin.ignore();

    while (true) {
        cout << "Enter Role (e.g., Receptionist, Nurse, Specialist Doctor): ";
        getline(cin, role);
        try { Employee::validateRole(role); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter Name: ";
        getline(cin, name);
        try { Employee::validateName(name); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter Phone Number: ";
        getline(cin, phone);
        try { Employee::validatePhoneNumber(phone); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter E-mail Address: ";
        getline(cin, email);
        try { Employee::validateEmail(email); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    if (role == "Specialist Doctor") {
        while (true) {
            cout << "Enter Doctor Index Number: ";
            getline(cin, doctorIndexNumber);
            try { Employee::validateStringNotEmpty(doctorIndexNumber, "Doctor Index Number"); break; }
            catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
        }
    }

    if (controller.createEmployee(role, name, phone, email, doctorIndexNumber)) {
        cout << "\nEmployee created successfully! Confirm save? (Y/N): ";
        char confirm;
        cin >> confirm;
        if (toupper(confirm) == 'Y') {
            if (controller.saveEmployee()) {
                cout << "Success: Employee saved in the system!" << endl;
            } else {
                cout << "Error: " << controller.getLastError() << endl;
            }
        } else {
            cout << "Operation cancelled." << endl;
        }
    } else {
        cout << "Error: " << controller.getLastError() << endl;
    }
}

void runUS11(ParameterRepository& paramRepo) {
    ParameterController controller(paramRepo);
    string code, name, description, metric;

    cout << "\n--- REGISTER A PARAMETER ---" << endl;
    cin.ignore();

    while (true) {
        cout << "Enter Code (5 alphanumeric chars): ";
        getline(cin, code);
        try { Parameter::validateCode(code); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter Name: ";
        getline(cin, name);
        try { Parameter::validateName(name); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter Description: ";
        getline(cin, description);
        try { Parameter::validateStringNotEmpty(description, "Description"); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter Metric: ";
        getline(cin, metric);
        try { Parameter::validateMetric(metric); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    char isNumeric;
    cout << "Is this a numeric metric with reference values? (Y/N): ";
    cin >> isNumeric;

    bool numeric = (toupper(isNumeric) == 'Y');
    double minVal = 0.0, maxVal = 0.0;

    if (numeric) {
        while (true) {
            cout << "Enter Minimum Reference Value: ";
            cin >> minVal;
            cout << "Enter Maximum Reference Value: ";
            cin >> maxVal;

            try {
                Parameter::validateReferenceValues(minVal, maxVal);
                break;
            }
            catch (const exception& e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
    }

    if (controller.createParameter(code, name, description, metric, numeric, minVal, maxVal)) {
        cout << "\nParameter created successfully! Confirm save? (Y/N): ";
        char confirm;
        cin >> confirm;
        if (toupper(confirm) == 'Y') {
            if (controller.saveParameter()) {
                cout << "Success: Parameter saved in the system!" << endl;
            } else {
                cout << "Error: " << controller.getLastError() << endl;
            }
        } else {
            cout << "Operation cancelled." << endl;
        }
    } else {
        cout << "Error: " << controller.getLastError() << endl;
    }
}

void runUS10(TestTypeRepository& ttRepo, ParameterRepository& paramRepo) {
    TestTypeController controller(ttRepo);
    string internalCode, nhsCode, description;

    cout << "\n--- REGISTER A TEST TYPE ---" << endl;
    cout << "Enter Internal Code (4 digits): ";
    cin >> internalCode;
    cout << "Enter NHS Code (5 alphanumeric chars): ";
    cin >> nhsCode;
    cin.ignore();
    cout << "Enter Description: ";
    getline(cin, description);

    vector<Parameter> allParams = paramRepo.getParameters();
    vector<Parameter> selectedParams;

    if (allParams.empty()) {
        cout << "\nWarning: No parameters available in the system! You must create parameters first (US11)." << endl;
        return;
    }

    cout << "\n--- Select Parameters ---" << endl;
    for (size_t i = 0; i < allParams.size(); i++) {
        cout << i + 1 << ". " << allParams[i].getName() << " (" << allParams[i].getCode() << ")" << endl;
    }

    cout << "Enter parameter number to add (0 to stop): ";
    int choice;
    while (cin >> choice && choice != 0) {
        if (choice > 0 && choice <= allParams.size()) {
            selectedParams.push_back(allParams[choice - 1]);
            cout << "Parameter added! Add another or 0 to finish: ";
        } else {
            cout << "Invalid choice! Add another or 0 to finish: ";
        }
    }

    if (selectedParams.empty()) {
         cout << "Error: You must select at least one parameter." << endl;
         return;
    }

    if (controller.createTestType(internalCode, nhsCode, description, selectedParams)) {
        cout << "\nTest Type created successfully! Confirm save? (Y/N): ";
        char confirm;
        cin >> confirm;
        if (toupper(confirm) == 'Y') {
            if (controller.saveTestType()) {
                cout << "Success: Test Type saved in the system!" << endl;
            } else {
                cout << "Error: Internal Code or NHS Code already exists!" << endl;
            }
        } else {
            cout << "Operation cancelled." << endl;
        }
    } else {
        cout << "Error: Invalid data provided. Check ACs." << endl;
    }
}

int main() {
    TestTypeRepository testTypeRepository;
    ParameterRepository parameterRepository;
    EmployeeRepository employeeRepository;

    int option;
    do {
        cout << "\n=== MAIN MENU ===" << endl;
        cout << "1. Register a Parameter (US11)" << endl;
        cout << "2. Register a Test Type (US10)" << endl;
        cout << "3. Register an Employee (US12)" << endl;
        cout << "4. View Employees by Role (US13)" << endl;
        cout << "0. Exit" << endl;
        cout << "Select an option: ";
        cin >> option;

        switch (option) {
        case 1: runUS11(parameterRepository); break;
        case 2: runUS10(testTypeRepository, parameterRepository); break;
        case 3: runUS12(employeeRepository); break;
        case 4: runUS13(employeeRepository); break;
        case 0: cout << "Exiting..." << endl; break;
        default: cout << "Invalid option!" << endl;
        }
    } while (option != 0);

    return 0;
}
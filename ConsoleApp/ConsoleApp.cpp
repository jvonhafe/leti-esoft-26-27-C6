#include <iostream>
#include <string>
#include "../Core/headers/domain/TestTypeRepository.h"
#include "../Core/headers/domain/ParameterRepository.h"
#include "../Core/headers/controllers/TestTypeController.h"
#include "../Core/headers/controllers/ParameterController.h"

using namespace std;

void runUS11(ParameterRepository& paramRepo) {
    ParameterController controller(paramRepo);
    string code, name, description, metric;

    cout << "\n--- REGISTER A PARAMETER ---" << endl;
    cout << "Enter Code (5 alphanumeric chars): ";
    cin >> code;
    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Description: ";
    getline(cin, description);
    cout << "Enter Metric: ";
    getline(cin, metric);

    char isNumeric;
    cout << "Is this a numeric metric with reference values? (Y/N): ";
    cin >> isNumeric;

    bool numeric = (toupper(isNumeric) == 'Y');
    double minVal = 0.0, maxVal = 0.0;

    if (numeric) {
        cout << "Enter Minimum Reference Value: ";
        cin >> minVal;
        cout << "Enter Maximum Reference Value: ";
        cin >> maxVal;
    }

    if (controller.createParameter(code, name, description, metric, numeric, minVal, maxVal)) {
        cout << "\nParameter created successfully! Confirm save? (Y/N): ";
        char confirm;
        cin >> confirm;
        if (toupper(confirm) == 'Y') {
            if (controller.saveParameter()) {
                cout << "Success: Parameter saved in the system!" << endl;
            } else {
                cout << "Error: Parameter Code already exists!" << endl;
            }
        } else {
            cout << "Operation cancelled." << endl;
        }
    } else {
        cout << "Error: Invalid data. Check ACs (5 chars for Code, no empty fields)." << endl;
    }
}
// ... (A função runUS10 e main() continuam exatamente iguais) ...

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

    // Agora vamos buscar os parâmetros REAIS criados na US11!
    vector<Parameter> allParams = paramRepo.getParameters();
    vector<Parameter> selectedParams;

    if (allParams.empty()) {
        cout << "\nWarning: No parameters available in the system! You must create parameters first (US11)." << endl;
        return; // Bloqueia a criação do TestType se não houver parâmetros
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
    // "Bases de dados" em memória
    TestTypeRepository testTypeRepository;
    ParameterRepository parameterRepository;

    int option;
    do {
        cout << "\n=== MAIN MENU ===" << endl;
        cout << "1. Register a Parameter (US11)" << endl;
        cout << "2. Register a Test Type (US10)" << endl;
        cout << "0. Exit" << endl;
        cout << "Select an option: ";
        cin >> option;

        switch (option) {
            case 1:
                runUS11(parameterRepository);
                break;
            case 2:
                runUS10(testTypeRepository, parameterRepository);
                break;
            case 0:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid option!" << endl;
        }
    } while (option != 0);

    return 0;
}
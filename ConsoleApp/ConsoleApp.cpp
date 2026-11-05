#include <iostream>
#include <string>
#include "../Core/headers/domain/TestTypeRepository.h"
#include "../Core/headers/controllers/TestTypeController.h"

using namespace std;

void runUS10(TestTypeRepository& ttRepo) {
    TestTypeController controller(ttRepo);
    string internalCode, nhsCode, description;

    cout << "\n--- REGISTER A TEST TYPE ---" << endl;
    cout << "Enter Internal Code (4 digits): ";
    cin >> internalCode;
    cout << "Enter NHS Code (5 alphanumeric chars): ";
    cin >> nhsCode;
    cin.ignore(); // Limpar o buffer
    cout << "Enter Description: ";
    getline(cin, description);

    // Na US10 precisamos de selecionar parâmetros. Como a US11 (Parameters) ainda
    // não está feita, passamos uma lista vazia provisoriamente para testar.
    vector<Parameter> emptyParams;

    if (controller.createTestType(internalCode, nhsCode, description, emptyParams)) {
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
        cout << "Error: Invalid data provided. Check ACs (4 digits for Internal, 5 for NHS)." << endl;
    }
}

int main() {
    // "Base de dados" em memória (partilhada pela aplicação)
    TestTypeRepository testTypeRepository;

    int option;
    do {
        cout << "\n=== MAIN MENU ===" << endl;
        cout << "1. Register a Test Type (US10)" << endl;
        cout << "0. Exit" << endl;
        cout << "Select an option: ";
        cin >> option;

        switch (option) {
            case 1:
                runUS10(testTypeRepository);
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
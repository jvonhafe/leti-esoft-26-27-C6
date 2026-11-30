#include <iostream>
#include <string>
#include <vector>
#include "../Core/headers/domain/InMemoryTestTypeRepository.h"
#include "../Core/headers/domain/InMemoryParameterRepository.h"
#include "../Core/headers/domain/Parameter.h"
#include "../Core/headers/domain/InMemoryEmployeeRepository.h"
#include "../Core/headers/domain/Employee.h"
#include "../Core/headers/domain/SpecialistDoctor.h"
#include "../Core/headers/domain/InMemoryLaboratoryRepository.h"
#include "../Core/headers/domain/InMemoryClientRepository.h"
#include "../Core/headers/domain/InMemoryTestRepository.h"
#include "../Core/headers/controllers/TestTypeController.h"
#include "../Core/headers/controllers/ParameterController.h"
#include "../Core/headers/controllers/EmployeeController.h"
#include "../Core/headers/controllers/RegisterTestController.h"
#include "../Core/headers/controllers/RegisterClientController.h"
#include "../Core/headers/controllers/RegisterLaboratoryController.h"


using namespace std;

void runUS13(IEmployeeRepository& empRepo) {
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

    vector<shared_ptr<Employee>> list = controller.getEmployeesByRole(role);

    if (list.empty()) {
        cout << "\nNo employees found with the role: '" << role << "'." << endl;
    } else {
        cout << "\n--- LIST OF " << role << "S ---" << endl;
        for (const auto& emp : list) {
            cout << "ID: " << emp->getId()
                 << " | Name: " << emp->getName()
                 << " | Phone: " << emp->getPhoneNumber()
                 << " | E-mail: " << emp->getEmail();

            shared_ptr<SpecialistDoctor> doctor = dynamic_pointer_cast<SpecialistDoctor>(emp);
            if (doctor != nullptr) {
                cout << " | Doctor Index: " << doctor->getDoctorIndexNumber();
            }
            cout << endl;
        }
    }
}

void runUS12(IEmployeeRepository& empRepo) {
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
        cout << "Enter Phone Number (9 or 11 digits): ";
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

    bool created = (role == "Specialist Doctor")
        ? controller.createSpecialistDoctor(role, name, phone, email, doctorIndexNumber)
        : controller.createEmployee(role, name, phone, email);

    if (created) {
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

void runUS11(IParameterRepository& paramRepo) {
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

    bool created = numeric
        ? controller.createParameter(code, name, description, metric, minVal, maxVal)
        : controller.createParameter(code, name, description, metric);

    if (created) {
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

void runUS10(ITestTypeRepository& ttRepo, IParameterRepository& paramRepo) {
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
        if (choice > 0 && static_cast<size_t>(choice) <= allParams.size()) {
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
                cout << "Error: " << controller.getLastError() << endl;
            }
        } else {
            cout << "Operation cancelled." << endl;
        }
    } else {
        cout << "Error: " << controller.getLastError() << endl;
    }
}

void runUS14(ILaboratoryRepository& labRepo, ITestTypeRepository& ttRepo) {
    RegisterLaboratoryController controller(labRepo, ttRepo);
    string code, name, address, phoneNumber, tin;

    cout << "\n--- REGISTER A CLINICAL ANALYSIS LABORATORY (US14) ---" << endl;

    vector<TestType> allTestTypes = controller.getTestTypes();
    if (allTestTypes.empty()) {
        cout << "Warning: No test types registered in the system! Register a test type first (US10)." << endl;
        return;
    }

    cin.ignore();

    while (true) {
        cout << "Enter Laboratory Code (5 alphanumeric chars): ";
        getline(cin, code);
        try { ClinicalAnalysisLaboratory::validateCode(code); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter Laboratory Name (max. 20 chars): ";
        getline(cin, name);
        try { ClinicalAnalysisLaboratory::validateName(name); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter Address (max. 30 chars): ";
        getline(cin, address);
        try { ClinicalAnalysisLaboratory::validateAddress(address); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter Phone Number (9 or 11 digits): ";
        getline(cin, phoneNumber);
        try { ClinicalAnalysisLaboratory::validatePhoneNumber(phoneNumber); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter TIN (9 or 10 digits): ";
        getline(cin, tin);
        try { ClinicalAnalysisLaboratory::validateTin(tin); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    vector<TestType> selectedTestTypes;
    cout << "\n--- Select Supported Test Types ---" << endl;
    for (size_t i = 0; i < allTestTypes.size(); i++) {
        cout << i + 1 << ". " << allTestTypes[i].getDescription()
             << " (Code: " << allTestTypes[i].getInternalCode() << ")" << endl;
    }

    cout << "Enter test type number to add (0 to finish): ";
    int choice;
    while (cin >> choice && choice != 0) {
        if (choice > 0 && static_cast<size_t>(choice) <= allTestTypes.size()) {
            selectedTestTypes.push_back(allTestTypes[choice - 1]);
            cout << "Test type added! Add another or 0 to finish: ";
        } else {
            cout << "Invalid choice! Add another or 0 to finish: ";
        }
    }

    if (!controller.createLaboratory(code, name, address, phoneNumber, tin, selectedTestTypes)) {
        cout << "Error: " << controller.getLastError() << endl;
        return;
    }

    const ClinicalAnalysisLaboratory& lab = controller.getCurrentLaboratory().value();
    cout << "\n--- LABORATORY SUMMARY ---" << endl;
    cout << "Code                 : " << lab.getCode() << endl;
    cout << "Name                 : " << lab.getName() << endl;
    cout << "Address              : " << lab.getAddress() << endl;
    cout << "Phone Number         : " << lab.getPhoneNumber() << endl;
    cout << "TIN                  : " << lab.getTin() << endl;
    cout << "Supported Test Types : " << lab.getSupportedTestTypes().size() << " selected" << endl;

    cout << "\nConfirm save? (Y/N): ";
    char confirm;
    cin >> confirm;
    if (toupper(confirm) == 'Y') {
        if (controller.saveLaboratory()) {
            cout << "Success: Clinical Analysis Laboratory saved in the system!" << endl;
        } else {
            cout << "Error: " << controller.getLastError() << endl;
        }
    } else {
        cout << "Operation cancelled." << endl;
    }
}

void runUS21(ITestRepository& testRepo,
             ILaboratoryRepository& labRepo,
             IClientRepository& clientRepo,
             ITestTypeRepository& ttRepo) {
    RegisterTestController controller(testRepo, labRepo, clientRepo, ttRepo);

    cout << "\n--- REGISTER A TEST FOR A CLIENT (US21) ---" << endl;

    // 1. Selecionar Laboratório (AC21-1 e AC21-2)
    vector<ClinicalAnalysisLaboratory> labs = controller.getLaboratories();
    if (labs.empty()) {
        cout << "Warning: No laboratories registered in the system! Register a laboratory first (US14)." << endl;
        return;
    }

    cout << "\n--- Select Laboratory ---" << endl;
    for (size_t i = 0; i < labs.size(); i++) {
        cout << i + 1 << ". [" << labs[i].getCode() << "] " << labs[i].getName()
             << " (" << labs[i].getAddress() << ")" << endl;
    }

    int labChoice;
    cout << "Select laboratory number: ";
    cin >> labChoice;
    if (labChoice < 1 || static_cast<size_t>(labChoice) > labs.size()) {
        cout << "Error: Invalid laboratory selection." << endl;
        return;
    }
    ClinicalAnalysisLaboratory selectedLab = labs[labChoice - 1];

    // 2. Identificar Cliente registado (por NIF / TIN)
    string clientTin;
    cout << "\nEnter Client TIN (NIF) [Seeded demo TIN: 234567890]: ";
    cin >> clientTin;

    auto clientOpt = controller.getClientByTin(clientTin);
    if (!clientOpt.has_value()) {
        cout << "Error: Client with TIN '" << clientTin << "' not found! Register the client first (US20)." << endl;
        return;
    }
    Client selectedClient = clientOpt.value();
    cout << "Client found: " << selectedClient.getName()
         << " (NHS: " << selectedClient.getNhsNumber() << ")" << endl;

    // 3. Selecionar Tipo de Teste
    vector<TestType> testTypes = controller.getTestTypes();
    if (testTypes.empty()) {
        cout << "Warning: No test types registered in the system! Register a test type first (US10)." << endl;
        return;
    }

    cout << "\n--- Select Test Type ---" << endl;
    for (size_t i = 0; i < testTypes.size(); i++) {
        cout << i + 1 << ". " << testTypes[i].getDescription()
             << " (Code: " << testTypes[i].getInternalCode() << ")" << endl;
    }

    int ttChoice;
    cout << "Select test type number: ";
    cin >> ttChoice;
    if (ttChoice < 1 || static_cast<size_t>(ttChoice) > testTypes.size()) {
        cout << "Error: Invalid test type selection." << endl;
        return;
    }
    TestType selectedTestType = testTypes[ttChoice - 1];

    // 4. Selecionar Parâmetros do Tipo de Teste
    vector<Parameter> availableParams = selectedTestType.getParameters();
    vector<Parameter> selectedParams;

    cout << "\n--- Select Parameters to Analyze ---" << endl;
    for (size_t i = 0; i < availableParams.size(); i++) {
        cout << i + 1 << ". " << availableParams[i].getName()
             << " (" << availableParams[i].getCode() << ")" << endl;
    }

    cout << "Enter parameter number to add (0 to finish): ";
    int pChoice;
    while (cin >> pChoice && pChoice != 0) {
        if (pChoice > 0 && static_cast<size_t>(pChoice) <= availableParams.size()) {
            selectedParams.push_back(availableParams[pChoice - 1]);
            cout << "Parameter added! Add another or 0 to finish: ";
        } else {
            cout << "Invalid choice! Add another or 0 to finish: ";
        }
    }

    if (selectedParams.empty()) {
        cout << "Error: At least one parameter must be selected." << endl;
        return;
    }

    // 5. Introduzir Código NHS do Teste
    string nhsCode;
    cout << "\nEnter Test NHS Code (12 alphanumeric characters): ";
    cin >> nhsCode;

    // 6. Criar e confirmar registo
    if (controller.createTest(nhsCode, selectedClient, selectedLab, selectedTestType, selectedParams)) {
        const Test* created = controller.getCurrentTest();
        cout << "\n--- TEST SUMMARY ---" << endl;
        cout << "Internal Code : " << created->getInternalCode() << endl;
        cout << "NHS Code      : " << created->getNhsCode() << endl;
        cout << "Laboratory    : " << created->getLaboratory().getName() << " [" << created->getLaboratory().getCode() << "]" << endl;
        cout << "Client        : " << created->getClient().getName() << " (TIN: " << created->getClient().getTin() << ")" << endl;
        cout << "Test Type     : " << created->getTestType().getDescription() << endl;
        cout << "Parameters    : " << created->getParameters().size() << " selected" << endl;
        cout << "Date          : " << created->getRegistrationDate() << endl;

        cout << "\nConfirm save? (Y/N): ";
        char confirm;
        cin >> confirm;
        if (toupper(confirm) == 'Y') {
            if (controller.saveTest()) {
                cout << "Success: Test registered in the system!" << endl;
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

void runUS20(IClientRepository& clientRepo) {
    RegisterClientController controller(clientRepo);
    string name, citizenCard, nhs, tin, birthDate, phone, email, sex;

    cout << "\n--- REGISTER A CLIENT (US20) ---" << endl;
    cin.ignore();

    // Mandatory fields (AC20-2): the same validations of the domain are used to re-prompt immediately.
    while (true) {
        cout << "Enter Name (max. 35 characters): ";
        getline(cin, name);
        try { Client::validateName(name); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }
    while (true) {
        cout << "Enter Citizen Card Number (8 or 16 digits): ";
        getline(cin, citizenCard);
        try { Client::validateCitizenCardNumber(citizenCard); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }
    while (true) {
        cout << "Enter NHS Number (9 or 10 digits): ";
        getline(cin, nhs);
        try { Client::validateNhsNumber(nhs); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }
    while (true) {
        cout << "Enter Tax Identification Number - TIF (9 or 10 digits): ";
        getline(cin, tin);
        try { Client::validateTin(tin); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }
    while (true) {
        cout << "Enter Birth Date (YYYY-MM-DD or DD/MM/YYYY): ";
        getline(cin, birthDate);
        try { Client::validateBirthDate(birthDate); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }
    while (true) {
        cout << "Enter Phone Number (9 or 11 digits): ";
        getline(cin, phone);
        try { Client::validatePhoneNumber(phone); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }
    while (true) {
        cout << "Enter E-mail Address: ";
        getline(cin, email);
        try { Client::validateEmail(email); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    // Optional field (AC20-2): press Enter to skip.
    while (true) {
        cout << "Enter Sex (Male/Female/Other) or press Enter to skip: ";
        getline(cin, sex);
        try { Client::validateSex(sex); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    bool created = sex.empty()
        ? controller.createClient(citizenCard, nhs, tin, birthDate, phone, email, name)
        : controller.createClient(citizenCard, nhs, tin, birthDate, phone, email, name, sex);

    if (!created) {
        cout << "Error: " << controller.getLastError() << endl;
        return;
    }

    const Client& client = controller.getCurrentClient().value();
    cout << "\n--- CLIENT SUMMARY ---" << endl;
    cout << "Name           : " << client.getName() << endl;
    cout << "Citizen Card   : " << client.getCitizenCardNumber() << endl;
    cout << "NHS Number     : " << client.getNhsNumber() << endl;
    cout << "TIF            : " << client.getTin() << endl;
    cout << "Birth Date     : " << client.getBirthDate() << endl;
    cout << "Sex            : " << (client.getSex().empty() ? "(not provided)" : client.getSex()) << endl;
    cout << "Phone Number   : " << client.getPhoneNumber() << endl;
    cout << "E-mail         : " << client.getEmail() << endl;

    cout << "\nConfirm save? (Y/N): ";
    char confirm;
    cin >> confirm;
    if (toupper(confirm) == 'Y') {
        if (controller.saveClient()) {
            cout << "Success: Client saved in the system!" << endl;
        } else {
            cout << "Error: " << controller.getLastError() << endl;
        }
    } else {
        cout << "Operation cancelled." << endl;
    }
}

int main() {
    InMemoryTestTypeRepository testTypeRepository;
    InMemoryParameterRepository parameterRepository;
    InMemoryEmployeeRepository employeeRepository;
    InMemoryLaboratoryRepository laboratoryRepository;
    InMemoryClientRepository clientRepository;
    InMemoryTestRepository testRepository;

    // Dados base pré-carregados para demonstração imediata da US21
    laboratoryRepository.save(ClinicalAnalysisLaboratory("LAB01", "Porto Central Lab", "Rua da Alegria 100", "221234567", "501234567"));
    clientRepository.save(Client("12345678", "987654321", "234567890", "1995-05-20", "912345678", "joao@email.com", "Joao Silva", "Male"));

    int option;
    do {
        cout << "\n=== Console UKLabsMS APP ===" << endl;
        cout << "1. Register a Parameter (US11)" << endl;
        cout << "2. Register a Test Type (US10)" << endl;
        cout << "3. Register an Employee (US12)" << endl;
        cout << "4. View Employees by Role (US13)" << endl;
        cout << "5. Register a Test for a Client (US21)" << endl;
        cout << "6. Register a Client (US20)" << endl;
        cout << "7. Register a Clinical Analysis Laboratory (US14)" << endl;
        cout << "0. Exit" << endl;
        cout << "Select an option: ";
        cin >> option;

        switch (option) {
        case 1: runUS11(parameterRepository); break;
        case 2: runUS10(testTypeRepository, parameterRepository); break;
        case 3: runUS12(employeeRepository); break;
        case 4: runUS13(employeeRepository); break;
        case 5: runUS21(testRepository, laboratoryRepository, clientRepository, testTypeRepository); break;
        case 6: runUS20(clientRepository); break;
        case 7: runUS14(laboratoryRepository, testTypeRepository); break;

        case 0: cout << "Exiting..." << endl; break;
        default: cout << "Invalid option!" << endl;
        }
    } while (option != 0);

    return 0;
}
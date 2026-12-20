#include <iostream>
#include <string>
#include <vector>
#include "../Core/headers/controllers/App.h"
#include "../Core/headers/domain/Parameter.h"
#include "../Core/headers/domain/Employee.h"
#include "../Core/headers/domain/SpecialistDoctor.h"
#include "../Core/headers/controllers/TestTypeController.h"
#include "../Core/headers/controllers/ParameterController.h"
#include "../Core/headers/controllers/EmployeeController.h"
#include "../Core/headers/controllers/RegisterTestController.h"
#include "../Core/headers/controllers/RegisterClientController.h"
#include "../Core/headers/controllers/RegisterLaboratoryController.h"
#include "../Core/headers/controllers/ViewTestHistoryController.h"
#include "../Core/headers/controllers/RecordSamplesController.h"
#include "../Core/headers/controllers/RecordResultsController.h"

using namespace std;

string selectEmployeeRole() {
    const vector<string> roles = {
        "Receptionist",
        "Medical Lab Technician",
        "Clinical Chemistry Technologist",
        "Specialist Doctor"
    };
    while (true) {
        cout << "Select Role:" << endl;
        for (size_t i = 0; i < roles.size(); i++) {
            cout << i + 1 << ". " << roles[i] << endl;
        }
        cout << "Option: ";
        int choice;
        if (cin >> choice && choice >= 1 && static_cast<size_t>(choice) <= roles.size()) {
            cin.ignore();
            return roles[choice - 1];
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: Invalid selection. Please choose a number between 1 and " << roles.size() << ".\n";
    }
}

string selectClientSex() {
    const vector<string> options = {
        "Male",
        "Female",
        "Prefer not to say"
    };
    while (true) {
        cout << "Select Sex (optional):" << endl;
        for (size_t i = 0; i < options.size(); i++) {
            cout << i + 1 << ". " << options[i] << endl;
        }
        cout << "0. Skip (leave blank)" << endl;
        cout << "Option: ";
        int choice;
        if (cin >> choice && choice >= 0 && static_cast<size_t>(choice) <= options.size()) {
            cin.ignore();
            if (choice == 0) return "";
            return options[choice - 1];
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: Invalid selection. Please choose a number between 0 and " << options.size() << ".\n";
    }
}

void runUS13() {
    EmployeeController controller;

    cout << "\n--- VIEW EMPLOYEES BY ROLE ---" << endl;
    string role = selectEmployeeRole();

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

void runUS12() {
    EmployeeController controller;
    string role, name, phone, email, doctorIndexNumber;

    cout << "\n--- REGISTER AN EMPLOYEE ---" << endl;

    role = selectEmployeeRole();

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
            cout << "Enter Doctor Index Number (5 digits):";
            getline(cin, doctorIndexNumber);
            try { SpecialistDoctor::validateDoctorIndexNumber(doctorIndexNumber); break; }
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

void runUS11() {
    ParameterController controller;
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

void runUS10() {
    TestTypeController controller;
    string internalCode, nhsCode, description;

    cout << "\n--- REGISTER A TEST TYPE ---" << endl;
    cout << "Enter Internal Code (4 digits): ";
    cin >> internalCode;
    cout << "Enter NHS Code (5 alphanumeric chars): ";
    cin >> nhsCode;
    cin.ignore();
    cout << "Enter Description: ";
    getline(cin, description);

    vector<Parameter> allParams = controller.getParameters();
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

void runUS14() {
    RegisterLaboratoryController controller;
    string code, address, phoneNumber, emailAddress, openingHour, closingHour;

    cout << "\n--- REGISTER A CLINICAL ANALYSIS LABORATORY (US14) ---" << endl;
    cin.ignore();

    while (true) {
        cout << "Enter Laboratory Code (5 alphanumeric chars): ";
        getline(cin, code);
        try { ClinicalAnalysisLaboratory::validateCode(code); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter Address: ";
        getline(cin, address);
        try { ClinicalAnalysisLaboratory::validateAddress(address); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter Phone Number (digits only, max. 15 digits): ";
        getline(cin, phoneNumber);
        try { ClinicalAnalysisLaboratory::validatePhoneNumber(phoneNumber); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter E-mail Address: ";
        getline(cin, emailAddress);
        try { ClinicalAnalysisLaboratory::validateEmailAddress(emailAddress); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    while (true) {
        cout << "Enter Opening Hour (24h HH:mm, e.g., 08:00): ";
        getline(cin, openingHour);
        cout << "Enter Closing Hour (24h HH:mm, e.g., 18:00): ";
        getline(cin, closingHour);
        try { ClinicalAnalysisLaboratory::validateHours(openingHour, closingHour); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }

    if (!controller.createLaboratory(code, address, phoneNumber, emailAddress, openingHour, closingHour)) {
        cout << "Error: " << controller.getLastError() << endl;
        return;
    }

    const ClinicalAnalysisLaboratory& lab = controller.getCurrentLaboratory().value();
    cout << "\n--- LABORATORY SUMMARY ---" << endl;
    cout << "Code          : " << lab.getCode() << endl;
    cout << "Address       : " << lab.getAddress() << endl;
    cout << "Phone Number  : " << lab.getPhoneNumber() << endl;
    cout << "E-mail        : " << lab.getEmailAddress() << endl;
    cout << "Opening Hour  : " << lab.getOpeningHour() << endl;
    cout << "Closing Hour  : " << lab.getClosingHour() << endl;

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

void runUS21() {
    RegisterTestController controller;

    cout << "\n--- REGISTER A TEST FOR A CLIENT (US21) ---" << endl;

    // 1. Selecionar Laboratório (AC21-1 e AC21-2)
    vector<ClinicalAnalysisLaboratory> labs = controller.getLaboratories();
    if (labs.empty()) {
        cout << "Warning: No laboratories registered in the system! Register a laboratory first (US14)." << endl;
        return;
    }

    cout << "\n--- Select Laboratory ---" << endl;
    for (size_t i = 0; i < labs.size(); i++) {
        cout << i + 1 << ". [" << labs[i].getCode() << "] " << labs[i].getAddress()
             << " (" << labs[i].getOpeningHour() << "-" << labs[i].getClosingHour() << ")" << endl;
    }

    int labChoice;
    cout << "Select laboratory number: ";
    cin >> labChoice;
    if (labChoice < 1 || static_cast<size_t>(labChoice) > labs.size()) {
        cout << "Error: Invalid laboratory selection." << endl;
        return;
    }
    ClinicalAnalysisLaboratory selectedLab = labs[labChoice - 1];

    // 2. Identificar Cliente registado (por Citizen Card Number)
    string citizenCard;
    cout << "\nEnter Client Citizen Card Number [Seeded demo CC: 12345678]: ";
    cin >> citizenCard;

    auto clientOpt = controller.getClientByCitizenCardNumber(citizenCard);
    if (!clientOpt.has_value()) {
        cout << "Error: Client with Citizen Card Number '" << citizenCard << "' not found! Register the client first (US20)." << endl;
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
        cout << "Laboratory    : [" << created->getLaboratory().getCode() << "] " << created->getLaboratory().getAddress() << endl;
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

void runUS20() {
    RegisterClientController controller;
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
        cout << "Enter Citizen Card Number (digits only): ";
        getline(cin, citizenCard);
        try { Client::validateCitizenCardNumber(citizenCard); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }
    while (true) {
        cout << "Enter NHS Number (digits only): ";
        getline(cin, nhs);
        try { Client::validateNhsNumber(nhs); break; }
        catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }
    while (true) {
        cout << "Enter Tax Identification Number - TIF (digits only): ";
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
        cout << "Enter Phone Number (digits only, max. 15 digits): ";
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

    // Optional field (AC20-2): selected from predefined menu.
    sex = selectClientSex();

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

void runUS31() {
    // Simulated authentication as the demo Client (no CC prompt during US31)
    App::getInstance()->setUserSession("Client", "12345678");
    ViewTestHistoryController controller;

    cout << "\n--- MY TEST HISTORY AND RESULTS (US31) ---" << endl;
    vector<Test> tests = controller.getClientCompletedTests();

    if (!controller.getLastError().empty()) {
        cout << "Error: " << controller.getLastError() << endl;
        return;
    }

    if (tests.empty()) {
        cout << "You currently have no completed tests with available results." << endl;
        return;
    }

    cout << "\nCompleted Tests (most recent first):" << endl;
    for (size_t i = 0; i < tests.size(); i++) {
        cout << i + 1 << ". [" << tests[i].getRegistrationDate() << "] "
             << tests[i].getTestType().getDescription()
             << " (NHS Code: " << tests[i].getNhsCode() << ")" << endl;
    }

    cout << "Select a test to view results (0 to go back): ";
    int choice;
    if (!(cin >> choice) || choice == 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    if (choice < 1 || static_cast<size_t>(choice) > tests.size()) {
        cout << "Error: Invalid selection." << endl;
        return;
    }

    const Test& selected = tests[choice - 1];
    cout << "\n--- TEST DETAILS ---" << endl;
    cout << "Sample Collection Date : " << selected.getRegistrationDate() << endl;
    cout << "Test Type              : " << selected.getTestType().getDescription() << endl;
    cout << "Laboratory             : [" << selected.getLaboratory().getCode() << "] "
         << selected.getLaboratory().getAddress() << endl;

    cout << "\n--- PARAMETER RESULTS ---" << endl;
    for (const auto& param : selected.getParameters()) {
        auto res = selected.getResultForParameter(param.getCode());
        cout << "- " << param.getName() << " (" << param.getCode() << "): ";
        if (res.has_value()) {
            cout << res->getValue() << " " << param.getMetric();
        } else {
            cout << "N/A";
        }
        if (param.getIsNumericMetric()) {
            cout << " [Reference: " << param.getMinimumReferenceValue()
                 << " - " << param.getMaximumReferenceValue() << " " << param.getMetric() << "]";
        }
        cout << endl;
    }

    cout << "\n--- SPECIALIST DOCTOR REPORT ---" << endl;
    if (selected.hasReport()) {
        const Report& rep = selected.getReport().value();
        cout << "Diagnosis : " << rep.getDiagnosis() << endl;
        if (!rep.getDoctorName().empty()) {
            cout << "Doctor    : " << rep.getDoctorName() << endl;
        }
        cout << "Date      : " << rep.getDate() << endl;
    }
}

void runUS40() {
    // 1. Simulated authentication as Medical Lab Technician associated with LAB01
    App* app = App::getInstance();
    app->setUserSession("Medical Lab Technician", "LAB01");
    auto session = app->getUserSession();

    if (session.role != "Medical Lab Technician") {
        cout << "\nError: Access denied. Only a Medical Lab Technician can record samples (US40)." << endl;
        return;
    }

    string labCode = session.userId;
    RecordSamplesController controller;

    cout << "\n--- RECORD SAMPLES FOR A TEST (US40) ---" << endl;
    cout << "Laboratory: " << labCode << endl;

    // 2. List only tests awaiting sample collection in this laboratory
    vector<Test> pendingTests = controller.getTestsAwaitingSamples(labCode);
    if (pendingTests.empty()) {
        cout << "No tests awaiting sample collection in laboratory '" << labCode << "'." << endl;
        return;
    }

    cout << "\n--- Select a Test ---" << endl;
    for (size_t i = 0; i < pendingTests.size(); i++) {
        cout << i + 1 << ". Client: " << pendingTests[i].getClient().getName()
             << " | Type: " << pendingTests[i].getTestType().getDescription()
             << " | NHS Code: " << pendingTests[i].getNhsCode() << endl;
    }

    int testChoice;
    cout << "Select test number (0 to cancel): ";
    if (!(cin >> testChoice) || testChoice == 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Operation cancelled." << endl;
        return;
    }
    if (testChoice < 1 || static_cast<size_t>(testChoice) > pendingTests.size()) {
        cout << "Error: Invalid test selection." << endl;
        return;
    }

    const Test& selectedTest = pendingTests[testChoice - 1];

    // 3. Specify number of samples (>= 1, no max)
    int sampleCount = 0;
    cout << "Enter number of samples to record (minimum 1): ";
    if (!(cin >> sampleCount) || sampleCount < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: At least one sample must be recorded." << endl;
        return;
    }

    // 4. Confirm and record all samples at once (barcodes are NOT displayed per professor)
    cout << "\nConfirm recording " << sampleCount << " sample(s) for "
         << selectedTest.getClient().getName() << " (" << selectedTest.getTestType().getDescription() << ")? (Y/N): ";
    char confirm;
    cin >> confirm;
    if (toupper(confirm) != 'Y') {
        cout << "Operation cancelled." << endl;
        return;
    }

    if (controller.recordSamples(selectedTest.getInternalCode(), sampleCount)) {
        cout << "Success: " << sampleCount << " sample(s) recorded successfully for the test!" << endl;
    } else {
        cout << "Error: " << controller.getLastError() << endl;
    }
}

void runUS50() {
    // 1. Simulated authentication as Clinical Chemistry Technologist
    App* app = App::getInstance();
    app->setUserSession("Clinical Chemistry Technologist", "LAB01");
    RecordResultsController controller;

    cout << "\n--- RECORD TEST RESULTS (US50) ---" << endl;

    // 2. Identify the test by the barcode of one of its samples (AC50-1)
    string barcode;
    cout << "Enter the sample barcode number [Seeded demo barcode: DEMO-0000000001]: ";
    cin >> barcode;
    cin.ignore(10000, '\n');

    if (!controller.identifyTestByBarcode(barcode)) {
        cout << "Error: " << controller.getLastError() << endl;
        return;
    }

    const Test& test = controller.getCurrentTest().value();
    cout << "\n--- TEST IDENTIFIED ---" << endl;
    cout << "Client      : " << test.getClient().getName() << endl;
    cout << "Test Type   : " << test.getTestType().getDescription() << endl;
    cout << "NHS Code    : " << test.getNhsCode() << endl;
    cout << "Collected on: " << test.getRegistrationDate() << endl;

    // 3. For each parameter: value + date and time of the chemical analysis
    vector<ResultEntry> entries;
    cout << "\n--- Enter the result of each parameter ---" << endl;
    for (const auto& param : controller.getParametersToRecord()) {
        ResultEntry entry;
        entry.parameterCode = param.getCode();

        cout << "\nParameter: " << param.getName() << " (" << param.getCode() << ")";
        if (param.getIsNumericMetric()) {
            cout << " [Reference: " << param.getMinimumReferenceValue() << " - "
                 << param.getMaximumReferenceValue() << " " << param.getMetric() << "]";
        } else {
            cout << " [" << param.getMetric() << "]";
        }
        cout << endl;

        while (true) {
            cout << "  Value obtained: ";
            getline(cin, entry.value);
            if (entry.value.find_first_not_of(" \t") == string::npos) {
                cout << "  Error: The value cannot be empty.\n";
                continue;
            }
            if (param.getIsNumericMetric()) {
                try {
                    size_t pos = 0;
                    stod(entry.value, &pos);
                    if (entry.value.substr(pos).find_first_not_of(" \t") != string::npos) throw invalid_argument("x");
                } catch (const exception&) {
                    cout << "  Error: This parameter requires a numeric value.\n";
                    continue;
                }
            }
            break;
        }
        while (true) {
            cout << "  Analysis date (YYYY-MM-DD): ";
            getline(cin, entry.date);
            try { TestResult::validateDate(entry.date); break; }
            catch (const exception& e) { cout << "  Error: " << e.what() << "\n"; }
        }
        while (true) {
            cout << "  Analysis time (HH:mm): ";
            getline(cin, entry.time);
            try { TestResult::validateTime(entry.time); break; }
            catch (const exception& e) { cout << "  Error: " << e.what() << "\n"; }
        }
        entries.push_back(entry);
    }

    // 4. Summary and confirmation
    cout << "\n--- RESULTS SUMMARY ---" << endl;
    for (const auto& e : entries) {
        cout << "- " << e.parameterCode << ": " << e.value << " (analysed on " << e.date << " at " << e.time << ")" << endl;
    }
    cout << "\nConfirm save? (Y/N): ";
    char confirm;
    cin >> confirm;
    if (toupper(confirm) != 'Y') {
        cout << "Operation cancelled." << endl;
        return;
    }

    if (controller.recordResults(entries)) {
        cout << "Success: Results recorded in the system! The test now awaits the Specialist Doctor's report." << endl;
    } else {
        cout << "Error: " << controller.getLastError() << endl;
    }
}

int main() {
    App* app = App::getInstance();

    //dados pre carregados para demonstração
    ClinicalAnalysisLaboratory demoLab("LAB01", "Rua da Alegria 100", "221234567", "porto@uklabs.co.uk", "08:00", "18:00");
    Client demoClient("12345678", "987654321", "234567890", "1995-05-20", "912345678", "joao@email.com", "Joao Silva", "Male");
    Parameter demoHb("HB001", "Hemoglobin", "Blood hemoglobin", "g/dL", true, 13.0, 17.0);
    Parameter demoCv("CV001", "Covid-19 Result", "PCR result", "pos/neg", false);
    TestType demoBlood("1001", "BLD01", "Blood Test", {demoHb});
    TestType demoCovid("1002", "COV01", "Covid-19 Test", {demoCv});

    app->getLaboratoryService()->save(demoLab);
    app->getClientService()->save(demoClient);
    app->getParameterService()->save(demoHb);
    app->getParameterService()->save(demoCv);
    app->getTestTypeService()->save(demoBlood);
    app->getTestTypeService()->save(demoCovid);

    Test olderCompleted("000000000001", "NHS000000001", demoClient, demoLab, demoBlood, {demoHb}, "2026-12-10 09:30");
    olderCompleted.addResult(TestResult("HB001", "14.8", "2026-12-10", "14:00"));
    olderCompleted.setReport(Report("Normal hemoglobin levels. No anomalies detected.", "2026-12-10 16:00", "Dr. Rui Silva"));
    app->getTestService()->save(olderCompleted);

    Test newerCompleted("000000000002", "NHS000000002", demoClient, demoLab, demoCovid, {demoCv}, "2026-12-18 11:15");
    newerCompleted.addResult(TestResult("CV001", "Negative", "2026-12-18", "15:00"));
    newerCompleted.setReport(Report("Negative for SARS-CoV-2.", "2026-12-18 17:30", "Dr. Rui Silva"));
    app->getTestService()->save(newerCompleted);

    Test pendingTest("000000000003", "NHS000000003", demoClient, demoLab, demoBlood, {demoHb}, "2026-12-19 10:00");
    app->getTestService()->save(pendingTest); //Sem relatório: não deve aparecer na US31

    // Teste com amostras já recolhidas (US40), à espera dos resultados (US50)
    Test awaitingResults("000000000004", "NHS000000004", demoClient, demoLab, demoBlood, {demoHb}, "2026-12-19 12:00");
    awaitingResults.addSamples({Sample("DEMO-0000000001")});
    app->getTestService()->save(awaitingResults);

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
        cout << "8. View My Test History and Results (US31)" << endl;
        cout << "9. Record Samples for a Test (US40)" << endl;
        cout << "10. Record Test Results (US50)" << endl;
        cout << "0. Exit" << endl;
        cout << "Select an option: ";
        cin >> option;

        switch (option) {
            case 1: runUS11(); break;
            case 2: runUS10(); break;
            case 3: runUS12(); break;
            case 4: runUS13(); break;
            case 5: runUS21(); break;
            case 6: runUS20(); break;
            case 7: runUS14(); break;
            case 8: runUS31(); break;
            case 9: runUS40(); break;
            case 10: runUS50(); break;
            case 0: cout << "Exiting..." << endl; break;
            default: cout << "Invalid option!" << endl;
        }
    } while (option != 0);

    return 0;
}
# Application User Manual

## 1. Introduction
Welcome to the Console UKLabsMS APP. This software was developed to manage the core information of the UK Labs clinical analysis laboratories, including parameters, test types, employees, laboratories, clients and the tests registered for them.

## 2. Getting Started
To use the application, you must run the compiled executable file from your terminal or IDE (e.g., CLion).

Upon running the application, you will be presented with the **Main Menu**.

The data is kept in memory, so it is lost when the application is closed. For an immediate demonstration, the application starts with one laboratory (code `LAB01`) and one client (Citizen Card Number `12345678`).

## 3. Main Menu
The Main Menu provides access to all the implemented features. To select an option, type the corresponding number and press `Enter`.

```text
=== Console UKLabsMS APP ===
1. Register a Parameter (US11)
2. Register a Test Type (US10)
3. Register an Employee (US12)
4. View Employees by Role (US13)
5. Register a Test for a Client (US21)
6. Register a Client (US20)
7. Register a Clinical Analysis Laboratory (US14)
0. Exit
```

**Suggested order to register a test from scratch:** Option 1 (parameter) -> Option 2 (test type) -> Option 7 (laboratory) -> Option 6 (client) -> Option 5 (test).

## 4. Option 1: Register a Parameter (US11)
This option allows you to register a new parameter that can be measured during a test.
1. Enter a unique **Code** (exactly 5 alphanumeric characters).
2. Enter a **Name** (must contain at least one letter).
3. Enter a brief **Description**.
4. Enter the **Metric** unit (e.g., `mg/dL`).
5. Specify if the metric is numeric (Y/N).
6. If yes, enter the **Minimum** and **Maximum** reference values (minimum must be strictly less than the maximum).
7. Confirm the save operation.

## 5. Option 2: Register a Test Type (US10)
This option allows you to register a new category of tests.
1. Enter a unique **Internal Code** (exactly 4 digits).
2. Enter a unique **NHS Code** (exactly 5 alphanumeric characters).
3. Enter a **Description**.
4. You will be presented with a list of available parameters (created via Option 1). Enter the number of the parameter you wish to add, or `0` to finish the selection. You must select at least one parameter.
5. Confirm the save operation.

## 6. Option 3: Register an Employee (US12)
This option allows you to register a new employee in the system.
1. Enter the employee's **Role** (must be one of: `Receptionist`, `Medical Lab Technician`, `Nurse`, `Specialist Doctor`, `Clinical Chemistry Technologist`).
2. Enter the **Name** (letters and spaces only).
3. Enter the **Phone Number** (9 or 11 digits, must be unique).
4. Enter the **E-mail Address** (must contain `@` and a domain, must be unique).
5. If the role is `Specialist Doctor`, you will also be prompted for the **Doctor Index Number**.
6. Confirm the save operation. The system will automatically generate a sequential ID.

## 7. Option 4: View Employees by Role (US13)
This option allows you to view a list of employees filtered by their role.
1. Enter the **Role** you want to search for.
2. The system will display a formatted list of all employees matching that role. If the role is `Specialist Doctor`, their specific Index Number will also be displayed.

## 8. Option 5: Register a Test for a Client (US21)
This option allows the Laboratory Receptionist to register a test for a client that is already registered.
1. Select the **Laboratory** where the test is registered from the list of registered laboratories.
2. Enter the client's **Citizen Card Number**. If no client has that number, the operation stops and you must register the client first (Option 6).
3. Select the **Test Type** from the list of registered test types (created via Option 2).
4. Select the **Parameters** to analyze, one at a time, and enter `0` to finish. You must select at least one parameter.
5. Enter the **Test NHS Code** (exactly 12 alphanumeric characters, must be unique).
6. Check the summary (the system generates the internal code and the registration date) and confirm the save operation.

If there are no registered laboratories or test types, the system warns you and the operation does not start.

## 9. Option 6: Register a Client (US20)
This option allows the Laboratory Receptionist to register a new client.
1. Enter the **Name** (mandatory, up to 35 characters).
2. Enter the **Citizen Card Number** (8 or 16 digits, must be unique).
3. Enter the **NHS Number** (9 or 10 digits, must be unique).
4. Enter the **Tax Identification Number - TIF** (9 or 10 digits, must be unique).
5. Enter the **Birth Date** (`YYYY-MM-DD` or `DD/MM/YYYY`, a real date that is not in the future).
6. Enter the **Phone Number** (9 or 11 digits).
7. Enter the **E-mail Address** (must contain `@` and a domain).
8. Enter the **Sex** (`Male`, `Female` or `Other`), or just press `Enter` to skip it. It is the only optional field.
9. Check the summary and confirm the save operation. If the Citizen Card Number, the NHS Number or the TIF is already registered, the system tells you which one and nothing is saved.

## 10. Option 7: Register a Clinical Analysis Laboratory (US14)
This option allows the Administrator to register a new laboratory.
1. Enter a unique **Code** (exactly 5 alphanumeric characters).
2. Enter the **Name** (up to 20 characters).
3. Enter the **Address** (up to 30 characters).
4. Enter the **Phone Number** (9 or 11 digits).
5. Enter the **TIN** (9 or 10 digits).
6. Select the **Supported Test Types** from the list of registered test types (created via Option 2). Enter `0` to finish. You must select at least one.
7. Check the summary and confirm the save operation. If the code already exists, the system shows an error and nothing is saved.

If there are no registered test types, the system warns you to register a test type first (Option 2).

## 11. Option 0: Exit
Terminates the application.

## 12. Error Handling
The application features real-time input validation. If you enter invalid data (e.g., a 4-character parameter code, a client with a future birth date or an unrecognized employee role), the system will immediately display an error message and prompt you to enter the information again. When the data is valid but already exists (e.g., a duplicated Citizen Card Number or laboratory code), the system shows an error when you confirm the save and nothing is stored.

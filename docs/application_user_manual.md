# Application User Manual

## 1. Introduction
Welcome to the Clinic Management System console application. This software was developed to manage the core information of the clinic, including tests, parameters, and employees.

## 2. Getting Started
To use the application, you must run the compiled executable file from your terminal or IDE (e.g., CLion).

Upon running the application, you will be presented with the **Main Menu**.

## 3. Main Menu
The Main Menu provides access to all the implemented features. To select an option, type the corresponding number and press `Enter`.

```text
=== MAIN MENU ===
1. Register a Parameter (US11)
2. Register a Test Type (US10)
3. Register an Employee (US12)
4. View Employees by Role (US13)
0. Exit
```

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
3. Enter the **Phone Number** (exactly 9 digits, must be unique).
4. Enter the **E-mail Address** (must contain `@` and a domain, must be unique).
5. If the role is `Specialist Doctor`, you will also be prompted for the **Doctor Index Number**.
6. Confirm the save operation. The system will automatically generate a sequential ID.

## 7. Option 4: View Employees by Role (US13)
This option allows you to view a list of employees filtered by their role.
1. Enter the **Role** you want to search for.
2. The system will display a formatted list of all employees matching that role. If the role is `Specialist Doctor`, their specific Index Number will also be displayed.

## 8. Option 0: Exit
Terminates the application.

## 9. Error Handling
The application features real-time input validation. If you enter invalid data (e.g., a 4-character parameter code or an unrecognized employee role), the system will immediately display an error message and prompt you to enter the information again.
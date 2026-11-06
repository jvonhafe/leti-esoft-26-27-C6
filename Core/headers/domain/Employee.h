#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string>
#include <stdexcept>
#include <vector>

class Employee {
protected:
    int id;
    std::string role;
    std::string name;
    std::string phoneNumber;
    std::string email;

public:
    static void validateStringNotEmpty(const std::string& str, const std::string& fieldName);
    static void validateRole(const std::string& role);
    static void validateName(const std::string& name);
    static void validatePhoneNumber(const std::string& phone);
    static void validateEmail(const std::string& email);

    Employee(int id, const std::string& role, const std::string& name,
             const std::string& phoneNumber, const std::string& email);

    virtual ~Employee() = default;

    int getId() const;
    std::string getRole() const;
    std::string getName() const;
    std::string getPhoneNumber() const;
    std::string getEmail() const;
};

#endif // EMPLOYEE_H
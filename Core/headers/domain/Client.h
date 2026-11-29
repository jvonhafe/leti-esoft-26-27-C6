#ifndef CLIENT_H
#define CLIENT_H

#include <string>

class Client {
private:
    std::string citizenCardNumber; // 16 dígitos, único (AC20-1)
    std::string nhsNumber;         // 10 dígitos, único (AC20-1)
    std::string tin;               // 10 dígitos, único (AC20-1)
    std::string birthDate;         // Formato DD/MM/YYYY ou YYYY-MM-DD
    std::string sex;               // Opcional (AC20-2)
    std::string phoneNumber;       // 11 dígitos, obrigatório
    std::string email;             // Obrigatório
    std::string name;              // Obrigatório

public:
    static void validateCitizenCardNumber(const std::string& cc);
    static void validateNhsNumber(const std::string& nhs);
    static void validateTin(const std::string& tin);
    static void validateBirthDate(const std::string& birthDate);
    static void validateSex(const std::string& sex);
    static void validatePhoneNumber(const std::string& phone);
    static void validateEmail(const std::string& email);
    static void validateName(const std::string& name);

    Client(const std::string& citizenCardNumber,
           const std::string& nhsNumber,
           const std::string& tin,
           const std::string& birthDate,
           const std::string& phoneNumber,
           const std::string& email,
           const std::string& name,
           const std::string& sex = "");

    std::string getCitizenCardNumber() const;
    std::string getNhsNumber() const;
    std::string getTin() const;
    std::string getBirthDate() const;
    std::string getSex() const;
    std::string getPhoneNumber() const;
    std::string getEmail() const;
    std::string getName() const;
};

#endif // CLIENT_H
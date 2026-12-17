#ifndef REGISTERCLIENTCONTROLLER_H
#define REGISTERCLIENTCONTROLLER_H

#include <memory>
#include <optional>
#include <string>
#include "../domain/services/ClientService.h"
#include "../domain/Client.h"

// US20 - Register a client.
class RegisterClientController {
private:
    std::shared_ptr<ClientService> service;
    std::optional<Client> currentClient;
    std::string lastError;

public:
    RegisterClientController();
    explicit RegisterClientController(std::shared_ptr<ClientService> service);

    // Variant without the optional Sex field (AC20-2).
    bool createClient(const std::string& citizenCardNumber,
                      const std::string& nhsNumber,
                      const std::string& tin,
                      const std::string& birthDate,
                      const std::string& phoneNumber,
                      const std::string& email,
                      const std::string& name);

    // Variant with the Sex field.
    bool createClient(const std::string& citizenCardNumber,
                      const std::string& nhsNumber,
                      const std::string& tin,
                      const std::string& birthDate,
                      const std::string& phoneNumber,
                      const std::string& email,
                      const std::string& name,
                      const std::string& sex);

    bool saveClient();

    const std::optional<Client>& getCurrentClient() const;
    std::string getLastError() const;
};

#endif // REGISTERCLIENTCONTROLLER_H

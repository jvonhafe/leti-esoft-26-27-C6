#ifndef ICLIENTREPOSITORY_H
#define ICLIENTREPOSITORY_H

#include <vector>
#include <string>
#include <optional>
#include "Client.h"

// Persistence abstraction for clients. Any storage mechanism (in-memory, relational
// database, ...) only has to implement this interface; controllers and UIs depend on it.
class IClientRepository {
public:
    virtual ~IClientRepository() = default;

    // Creator (GRASP): the repository creates the Client objects it will store (US20).
    // Variant without the optional Sex field (AC20-2) and variant with it.
    virtual Client createClient(const std::string& citizenCardNumber,
                                const std::string& nhsNumber,
                                const std::string& tin,
                                const std::string& birthDate,
                                const std::string& phoneNumber,
                                const std::string& email,
                                const std::string& name) const = 0;
    virtual Client createClient(const std::string& citizenCardNumber,
                                const std::string& nhsNumber,
                                const std::string& tin,
                                const std::string& birthDate,
                                const std::string& phoneNumber,
                                const std::string& email,
                                const std::string& name,
                                const std::string& sex) const = 0;

    // Returns false (and stores nothing) if the Citizen Card, NHS or TIN number
    // is already used by a registered client (AC20-1).
    virtual bool save(const Client& client) = 0;

    virtual bool existsByCitizenCardNumber(const std::string& citizenCardNumber) const = 0;
    virtual bool existsByNhsNumber(const std::string& nhsNumber) const = 0;
    virtual bool existsByTin(const std::string& tin) const = 0;

    virtual std::optional<Client> findByCitizenCardNumber(const std::string& citizenCardNumber) const = 0;
    virtual std::optional<Client> findByTin(const std::string& tin) const = 0;
    virtual std::optional<Client> findByNhsNumber(const std::string& nhsNumber) const = 0;
    virtual std::vector<Client> getAll() const = 0;
};

#endif // ICLIENTREPOSITORY_H

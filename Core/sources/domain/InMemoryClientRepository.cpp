#include "../../headers/domain/InMemoryClientRepository.h"

Client InMemoryClientRepository::createClient(const std::string& citizenCardNumber,
                                              const std::string& nhsNumber,
                                              const std::string& tin,
                                              const std::string& birthDate,
                                              const std::string& phoneNumber,
                                              const std::string& email,
                                              const std::string& name) const {
    return Client(citizenCardNumber, nhsNumber, tin, birthDate, phoneNumber, email, name);
}

Client InMemoryClientRepository::createClient(const std::string& citizenCardNumber,
                                              const std::string& nhsNumber,
                                              const std::string& tin,
                                              const std::string& birthDate,
                                              const std::string& phoneNumber,
                                              const std::string& email,
                                              const std::string& name,
                                              const std::string& sex) const {
    return Client(citizenCardNumber, nhsNumber, tin, birthDate, phoneNumber, email, name, sex);
}

bool InMemoryClientRepository::validateUniqueness(const Client& client) const {
    return !existsByCitizenCardNumber(client.getCitizenCardNumber()) &&
           !existsByNhsNumber(client.getNhsNumber()) &&
           !existsByTin(client.getTin());
}

bool InMemoryClientRepository::save(const Client& client) {
    if (!validateUniqueness(client)) {
        return false;
    }
    clients.push_back(client);
    return true;
}

bool InMemoryClientRepository::existsByCitizenCardNumber(const std::string& citizenCardNumber) const {
    return findByCitizenCardNumber(citizenCardNumber).has_value();
}

bool InMemoryClientRepository::existsByNhsNumber(const std::string& nhsNumber) const {
    return findByNhsNumber(nhsNumber).has_value();
}

bool InMemoryClientRepository::existsByTin(const std::string& tin) const {
    return findByTin(tin).has_value();
}

std::optional<Client> InMemoryClientRepository::findByCitizenCardNumber(const std::string& citizenCardNumber) const {
    for (const auto& c : clients) {
        if (c.getCitizenCardNumber() == citizenCardNumber) return c;
    }
    return std::nullopt;
}

std::optional<Client> InMemoryClientRepository::findByTin(const std::string& tin) const {
    for (const auto& c : clients) {
        if (c.getTin() == tin) return c;
    }
    return std::nullopt;
}

std::optional<Client> InMemoryClientRepository::findByNhsNumber(const std::string& nhsNumber) const {
    for (const auto& c : clients) {
        if (c.getNhsNumber() == nhsNumber) return c;
    }
    return std::nullopt;
}

std::vector<Client> InMemoryClientRepository::getAll() const {
    return clients;
}

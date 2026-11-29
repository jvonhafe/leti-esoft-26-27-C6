#include "../../headers/domain/InMemoryClientRepository.h"

bool InMemoryClientRepository::save(const Client& client) {
    // Valida AC20-1: CC, NHS e TIN únicos
    for (const auto& c : clients) {
        if (c.getCitizenCardNumber() == client.getCitizenCardNumber() ||
            c.getNhsNumber() == client.getNhsNumber() ||
            c.getTin() == client.getTin()) {
            return false;
            }
    }
    clients.push_back(client);
    return true;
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
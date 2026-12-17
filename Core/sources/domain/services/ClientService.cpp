#include "../../../headers/domain/services/ClientService.h"

ClientService::ClientService(std::shared_ptr<IClientRepository> repo)
    : repo(std::move(repo)) {}

Client ClientService::create(const std::string& citizenCardNumber, const std::string& nhsNumber,
                             const std::string& tin, const std::string& birthDate,
                             const std::string& phoneNumber, const std::string& email,
                             const std::string& name) const {
    return Client(citizenCardNumber, nhsNumber, tin, birthDate, phoneNumber, email, name);
}

Client ClientService::create(const std::string& citizenCardNumber, const std::string& nhsNumber,
                             const std::string& tin, const std::string& birthDate,
                             const std::string& phoneNumber, const std::string& email,
                             const std::string& name, const std::string& sex) const {
    return Client(citizenCardNumber, nhsNumber, tin, birthDate, phoneNumber, email, name, sex);
}

bool ClientService::save(const Client& client) {
    return repo->save(client);
}

bool ClientService::existsByCitizenCardNumber(const std::string& citizenCardNumber) const {
    return repo->existsByCitizenCardNumber(citizenCardNumber);
}

bool ClientService::existsByNhsNumber(const std::string& nhsNumber) const {
    return repo->existsByNhsNumber(nhsNumber);
}

bool ClientService::existsByTin(const std::string& tin) const {
    return repo->existsByTin(tin);
}

std::optional<Client> ClientService::findByCitizenCardNumber(const std::string& citizenCardNumber) const {
    return repo->findByCitizenCardNumber(citizenCardNumber);
}

std::optional<Client> ClientService::findByTin(const std::string& tin) const {
    return repo->findByTin(tin);
}

std::optional<Client> ClientService::findByNhsNumber(const std::string& nhsNumber) const {
    return repo->findByNhsNumber(nhsNumber);
}

std::vector<Client> ClientService::getAll() const {
    return repo->getAll();
}

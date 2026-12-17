#ifndef CLIENTSERVICE_H
#define CLIENTSERVICE_H

#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "../IClientRepository.h"

class ClientService {
private:
    std::shared_ptr<IClientRepository> repo;

public:
    explicit ClientService(std::shared_ptr<IClientRepository> repo);

    Client create(const std::string& citizenCardNumber, const std::string& nhsNumber,
                  const std::string& tin, const std::string& birthDate,
                  const std::string& phoneNumber, const std::string& email,
                  const std::string& name) const;
    Client create(const std::string& citizenCardNumber, const std::string& nhsNumber,
                  const std::string& tin, const std::string& birthDate,
                  const std::string& phoneNumber, const std::string& email,
                  const std::string& name, const std::string& sex) const;

    bool save(const Client& client);
    bool existsByCitizenCardNumber(const std::string& citizenCardNumber) const;
    bool existsByNhsNumber(const std::string& nhsNumber) const;
    bool existsByTin(const std::string& tin) const;
    std::optional<Client> findByCitizenCardNumber(const std::string& citizenCardNumber) const;
    std::optional<Client> findByTin(const std::string& tin) const;
    std::optional<Client> findByNhsNumber(const std::string& nhsNumber) const;
    std::vector<Client> getAll() const;
};

#endif // CLIENTSERVICE_H

#ifndef INMEMORYCLIENTREPOSITORY_H
#define INMEMORYCLIENTREPOSITORY_H

#include "IClientRepository.h"
#include <vector>

class InMemoryClientRepository : public IClientRepository {
private:
    std::vector<Client> clients;

    // AC20-1: Citizen Card, NHS and TIF numbers must each be unique.
    bool validateUniqueness(const Client& client) const;

public:
    Client createClient(const std::string& citizenCardNumber,
                        const std::string& nhsNumber,
                        const std::string& tin,
                        const std::string& birthDate,
                        const std::string& phoneNumber,
                        const std::string& email,
                        const std::string& name) const override;
    Client createClient(const std::string& citizenCardNumber,
                        const std::string& nhsNumber,
                        const std::string& tin,
                        const std::string& birthDate,
                        const std::string& phoneNumber,
                        const std::string& email,
                        const std::string& name,
                        const std::string& sex) const override;

    bool save(const Client& client) override;

    bool existsByCitizenCardNumber(const std::string& citizenCardNumber) const override;
    bool existsByNhsNumber(const std::string& nhsNumber) const override;
    bool existsByTin(const std::string& tin) const override;

    std::optional<Client> findByCitizenCardNumber(const std::string& citizenCardNumber) const override;
    std::optional<Client> findByTin(const std::string& tin) const override;
    std::optional<Client> findByNhsNumber(const std::string& nhsNumber) const override;
    std::vector<Client> getAll() const override;
};

#endif // INMEMORYCLIENTREPOSITORY_H

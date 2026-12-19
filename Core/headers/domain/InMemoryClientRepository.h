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

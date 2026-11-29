#ifndef INMEMORYCLIENTREPOSITORY_H
#define INMEMORYCLIENTREPOSITORY_H

#include "IClientRepository.h"
#include <vector>

class InMemoryClientRepository : public IClientRepository {
private:
    std::vector<Client> clients;

public:
    bool save(const Client& client) override;
    std::optional<Client> findByTin(const std::string& tin) const override;
    std::optional<Client> findByNhsNumber(const std::string& nhsNumber) const override;
    std::vector<Client> getAll() const override;
};

#endif // INMEMORYCLIENTREPOSITORY_H
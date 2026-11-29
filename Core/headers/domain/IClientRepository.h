#ifndef ICLIENTREPOSITORY_H
#define ICLIENTREPOSITORY_H

#include <vector>
#include <string>
#include <optional>
#include "Client.h"

class IClientRepository {
public:
    virtual ~IClientRepository() = default;
    virtual bool save(const Client& client) = 0;
    virtual std::optional<Client> findByTin(const std::string& tin) const = 0;
    virtual std::optional<Client> findByNhsNumber(const std::string& nhsNumber) const = 0;
    virtual std::vector<Client> getAll() const = 0;
};

#endif // ICLIENTREPOSITORY_H
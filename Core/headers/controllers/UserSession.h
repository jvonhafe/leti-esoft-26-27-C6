#ifndef USERSESSION_H
#define USERSESSION_H

#include <string>

struct UserSession {
    std::string role;
    std::string userId; // Para Client: Citizen Card Number; para Tech: lab code, etc.

    bool isAuthenticated() const {
        return !role.empty() && !userId.empty();
    }
};

#endif // USERSESSION_H

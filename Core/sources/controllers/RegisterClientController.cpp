#include "../../headers/controllers/RegisterClientController.h"
#include <exception>

RegisterClientController::RegisterClientController(IClientRepository& repository)
    : repository(repository) {}

bool RegisterClientController::createClient(const std::string& citizenCardNumber,
                                            const std::string& nhsNumber,
                                            const std::string& tin,
                                            const std::string& birthDate,
                                            const std::string& phoneNumber,
                                            const std::string& email,
                                            const std::string& name) {
    lastError.clear();
    currentClient.reset();
    try {
        currentClient = repository.createClient(citizenCardNumber, nhsNumber, tin, birthDate,
                                                phoneNumber, email, name);
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool RegisterClientController::createClient(const std::string& citizenCardNumber,
                                            const std::string& nhsNumber,
                                            const std::string& tin,
                                            const std::string& birthDate,
                                            const std::string& phoneNumber,
                                            const std::string& email,
                                            const std::string& name,
                                            const std::string& sex) {
    lastError.clear();
    currentClient.reset();
    try {
        currentClient = repository.createClient(citizenCardNumber, nhsNumber, tin, birthDate,
                                                phoneNumber, email, name, sex);
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool RegisterClientController::saveClient() {
    if (!currentClient.has_value()) {
        lastError = "No client created to save.";
        return false;
    }
    if (!repository.save(*currentClient)) {
        // Tell the user which number is already registered (AC20-1).
        if (repository.existsByCitizenCardNumber(currentClient->getCitizenCardNumber())) {
            lastError = "A client with this Citizen Card Number is already registered.";
        } else if (repository.existsByNhsNumber(currentClient->getNhsNumber())) {
            lastError = "A client with this NHS Number is already registered.";
        } else if (repository.existsByTin(currentClient->getTin())) {
            lastError = "A client with this TIF is already registered.";
        } else {
            lastError = "The client could not be saved.";
        }
        return false;
    }
    lastError.clear();
    return true;
}

const std::optional<Client>& RegisterClientController::getCurrentClient() const {
    return currentClient;
}

std::string RegisterClientController::getLastError() const {
    return lastError;
}

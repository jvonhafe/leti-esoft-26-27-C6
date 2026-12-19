#include "../../../headers/domain/services/LaboratoryService.h"

LaboratoryService::LaboratoryService(std::shared_ptr<ILaboratoryRepository> repo)
    : repo(std::move(repo)) {}

ClinicalAnalysisLaboratory LaboratoryService::create(const std::string& code,
                                                     const std::string& address,
                                                     const std::string& phoneNumber,
                                                     const std::string& emailAddress,
                                                     const std::string& openingHour,
                                                     const std::string& closingHour) const {
    return ClinicalAnalysisLaboratory(code, address, phoneNumber, emailAddress, openingHour, closingHour);
}

bool LaboratoryService::save(const ClinicalAnalysisLaboratory& lab) {
    return repo->save(lab);
}

bool LaboratoryService::existsByCode(const std::string& code) const {
    return repo->existsByCode(code);
}

bool LaboratoryService::existsByPhoneNumber(const std::string& phoneNumber) const {
    return repo->existsByPhoneNumber(phoneNumber);
}

bool LaboratoryService::existsByEmailAddress(const std::string& emailAddress) const {
    return repo->existsByEmailAddress(emailAddress);
}

std::optional<ClinicalAnalysisLaboratory> LaboratoryService::findByCode(const std::string& code) const {
    return repo->findByCode(code);
}

std::vector<ClinicalAnalysisLaboratory> LaboratoryService::getAll() const {
    return repo->getAll();
}

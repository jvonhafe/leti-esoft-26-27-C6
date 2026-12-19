#ifndef LABORATORYSERVICE_H
#define LABORATORYSERVICE_H

#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "../ILaboratoryRepository.h"

class LaboratoryService {
private:
    std::shared_ptr<ILaboratoryRepository> repo;

public:
    explicit LaboratoryService(std::shared_ptr<ILaboratoryRepository> repo);

    ClinicalAnalysisLaboratory create(const std::string& code,
                                      const std::string& address,
                                      const std::string& phoneNumber,
                                      const std::string& emailAddress,
                                      const std::string& openingHour,
                                      const std::string& closingHour) const;

    bool save(const ClinicalAnalysisLaboratory& lab);
    bool existsByCode(const std::string& code) const;
    bool existsByPhoneNumber(const std::string& phoneNumber) const;
    bool existsByEmailAddress(const std::string& emailAddress) const;
    std::optional<ClinicalAnalysisLaboratory> findByCode(const std::string& code) const;
    std::vector<ClinicalAnalysisLaboratory> getAll() const;
};

#endif // LABORATORYSERVICE_H

#ifndef INMEMORYLABORATORYREPOSITORY_H
#define INMEMORYLABORATORYREPOSITORY_H

#include "ILaboratoryRepository.h"
#include <vector>

class InMemoryLaboratoryRepository : public ILaboratoryRepository {
private:
    std::vector<ClinicalAnalysisLaboratory> laboratories;
    bool validateUniqueness(const ClinicalAnalysisLaboratory& lab) const;

public:
    bool save(const ClinicalAnalysisLaboratory& lab) override;
    bool existsByCode(const std::string& code) const override;
    bool existsByPhoneNumber(const std::string& phoneNumber) const override;
    bool existsByEmailAddress(const std::string& emailAddress) const override;
    std::optional<ClinicalAnalysisLaboratory> findByCode(const std::string& code) const override;
    std::vector<ClinicalAnalysisLaboratory> getAll() const override;
};

#endif // INMEMORYLABORATORYREPOSITORY_H
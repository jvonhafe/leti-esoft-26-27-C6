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
    ClinicalAnalysisLaboratory createLaboratory(const std::string& code,
                                                const std::string& name,
                                                const std::string& address,
                                                const std::string& phoneNumber,
                                                const std::string& tin,
                                                const std::vector<TestType>& supportedTestTypes) const override;
    bool existsByCode(const std::string& code) const override;
    std::optional<ClinicalAnalysisLaboratory> findByCode(const std::string& code) const override;
    std::vector<ClinicalAnalysisLaboratory> getAll() const override;
};

#endif // INMEMORYLABORATORYREPOSITORY_H
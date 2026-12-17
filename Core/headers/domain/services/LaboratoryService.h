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

    ClinicalAnalysisLaboratory create(const std::string& code, const std::string& name,
                                      const std::string& address, const std::string& phoneNumber,
                                      const std::string& tin,
                                      const std::vector<TestType>& supportedTestTypes) const;

    bool save(const ClinicalAnalysisLaboratory& lab);
    bool existsByCode(const std::string& code) const;
    std::optional<ClinicalAnalysisLaboratory> findByCode(const std::string& code) const;
    std::vector<ClinicalAnalysisLaboratory> getAll() const;
};

#endif // LABORATORYSERVICE_H

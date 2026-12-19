#ifndef ILABORATORYREPOSITORY_H
#define ILABORATORYREPOSITORY_H

#include <vector>
#include <string>
#include <optional>
#include "ClinicalAnalysisLaboratory.h"

class ILaboratoryRepository {
public:
    virtual ~ILaboratoryRepository() = default;

    virtual bool save(const ClinicalAnalysisLaboratory& lab) = 0;
    virtual bool existsByCode(const std::string& code) const = 0;
    virtual bool existsByPhoneNumber(const std::string& phoneNumber) const = 0;
    virtual bool existsByEmailAddress(const std::string& emailAddress) const = 0;
    virtual std::optional<ClinicalAnalysisLaboratory> findByCode(const std::string& code) const = 0;
    virtual std::vector<ClinicalAnalysisLaboratory> getAll() const = 0;
};

#endif // ILABORATORYREPOSITORY_H
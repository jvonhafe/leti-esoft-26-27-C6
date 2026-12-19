#include "../../headers/domain/InMemoryLaboratoryRepository.h"

bool InMemoryLaboratoryRepository::validateUniqueness(const ClinicalAnalysisLaboratory& lab) const {
    return !existsByCode(lab.getCode());
}

bool InMemoryLaboratoryRepository::save(const ClinicalAnalysisLaboratory& lab) {
    if (!validateUniqueness(lab)) {
        return false;
    }
    laboratories.push_back(lab);
    return true;
}

bool InMemoryLaboratoryRepository::existsByCode(const std::string& code) const {
    for (const auto& lab : laboratories) {
        if (lab.getCode() == code) return true;
    }
    return false;
}

std::optional<ClinicalAnalysisLaboratory> InMemoryLaboratoryRepository::findByCode(const std::string& code) const {
    for (const auto& lab : laboratories) {
        if (lab.getCode() == code) return lab;
    }
    return std::nullopt;
}

std::vector<ClinicalAnalysisLaboratory> InMemoryLaboratoryRepository::getAll() const {
    return laboratories;
}
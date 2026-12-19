#include "../../headers/domain/InMemoryLaboratoryRepository.h"
#include <algorithm>
#include <cctype>

static std::string toLowerLabStr(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return out;
}


bool InMemoryLaboratoryRepository::validateUniqueness(const ClinicalAnalysisLaboratory& lab) const {
    return !existsByCode(lab.getCode()) &&
       !existsByPhoneNumber(lab.getPhoneNumber()) &&
       !existsByEmailAddress(lab.getEmailAddress());
}

bool InMemoryLaboratoryRepository::save(const ClinicalAnalysisLaboratory& lab) {
    if (!validateUniqueness(lab)) {
        return false;
    }
    laboratories.push_back(lab);
    return true;
}

bool InMemoryLaboratoryRepository::existsByCode(const std::string& code) const {
    std::string target = toLowerLabStr(code);
    for (const auto& lab : laboratories) {
        if (toLowerLabStr(lab.getCode()) == target) return true;
    }
    return false;
}

bool InMemoryLaboratoryRepository::existsByPhoneNumber(const std::string& phoneNumber) const {
    for (const auto& lab : laboratories) {
        if (lab.getPhoneNumber() == phoneNumber) return true;
    }
    return false;
}

bool InMemoryLaboratoryRepository::existsByEmailAddress(const std::string& emailAddress) const {
    std::string target = toLowerLabStr(emailAddress);
    for (const auto& lab : laboratories) {
        if (toLowerLabStr(lab.getEmailAddress()) == target) return true;
    }
    return false;
}

std::optional<ClinicalAnalysisLaboratory> InMemoryLaboratoryRepository::findByCode(const std::string& code) const {
    std::string target = toLowerLabStr(code);
    for (const auto& lab : laboratories) {
        if (toLowerLabStr(lab.getCode()) == target) return lab;
    }
    return std::nullopt;
}

std::vector<ClinicalAnalysisLaboratory> InMemoryLaboratoryRepository::getAll() const {
    return laboratories;
}
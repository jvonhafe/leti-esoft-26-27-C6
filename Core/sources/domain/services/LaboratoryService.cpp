#include "../../../headers/domain/services/LaboratoryService.h"

LaboratoryService::LaboratoryService(std::shared_ptr<ILaboratoryRepository> repo)
    : repo(std::move(repo)) {}

ClinicalAnalysisLaboratory LaboratoryService::create(const std::string& code,
                                                     const std::string& name,
                                                     const std::string& address,
                                                     const std::string& phoneNumber,
                                                     const std::string& tin,
                                                     const std::vector<TestType>& supportedTestTypes) const {
    return ClinicalAnalysisLaboratory(code, name, address, phoneNumber, tin, supportedTestTypes);
}

bool LaboratoryService::save(const ClinicalAnalysisLaboratory& lab) {
    return repo->save(lab);
}

bool LaboratoryService::existsByCode(const std::string& code) const {
    return repo->existsByCode(code);
}

std::optional<ClinicalAnalysisLaboratory> LaboratoryService::findByCode(const std::string& code) const {
    return repo->findByCode(code);
}

std::vector<ClinicalAnalysisLaboratory> LaboratoryService::getAll() const {
    return repo->getAll();
}

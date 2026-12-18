#ifndef MOCKLABORATORYREPOSITORY_H
#define MOCKLABORATORYREPOSITORY_H

#include <gmock/gmock.h>
#include "../../Core/headers/domain/ILaboratoryRepository.h"

class MockLaboratoryRepository : public ILaboratoryRepository {
public:
    MOCK_METHOD(ClinicalAnalysisLaboratory, createLaboratory,
                (const std::string& code,
                 const std::string& name,
                 const std::string& address,
                 const std::string& phoneNumber,
                 const std::string& tin,
                 const std::vector<TestType>& supportedTestTypes),
                (const, override));

    MOCK_METHOD(bool, save, (const ClinicalAnalysisLaboratory& lab), (override));
    MOCK_METHOD(bool, existsByCode, (const std::string& code), (const, override));
    MOCK_METHOD(std::optional<ClinicalAnalysisLaboratory>, findByCode, (const std::string& code), (const, override));
    MOCK_METHOD(std::vector<ClinicalAnalysisLaboratory>, getAll, (), (const, override));
};

#endif // MOCKLABORATORYREPOSITORY_H
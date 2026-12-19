#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <memory>
#include "../mocks/MockLaboratoryRepository.h"
#include "../../Core/headers/domain/services/LaboratoryService.h"

using ::testing::_;
using ::testing::Return;
using ::testing::StrictMock;

class LaboratoryServiceTest : public ::testing::Test {
protected:
    std::shared_ptr<StrictMock<MockLaboratoryRepository>> mockRepo;
    std::unique_ptr<LaboratoryService> service;

    ClinicalAnalysisLaboratory sampleLab{"LAB01", "Rua da Alegria 100", "221234567", "porto@uklabs.co.uk", "08:00", "18:00"};

    void SetUp() override {
        mockRepo = std::make_shared<StrictMock<MockLaboratoryRepository>>();
        service = std::make_unique<LaboratoryService>(mockRepo);
    }
};

TEST_F(LaboratoryServiceTest, CreateReturnsLaboratoryWithGivenFields) {
    ClinicalAnalysisLaboratory created = service->create("LAB01", "Rua da Alegria 100", "221234567", "porto@uklabs.co.uk", "08:00", "18:00");
    EXPECT_EQ(created.getCode(), "LAB01");
    EXPECT_EQ(created.getEmailAddress(), "porto@uklabs.co.uk");
}

TEST_F(LaboratoryServiceTest, SaveReturnsTrueWhenRepositorySucceeds) {
    EXPECT_CALL(*mockRepo, save(_))
        .Times(1)
        .WillOnce(Return(true));

    EXPECT_TRUE(service->save(sampleLab));
}

TEST_F(LaboratoryServiceTest, SaveReturnsFalseWhenRepositoryFails) {
    EXPECT_CALL(*mockRepo, save(_))
        .Times(1)
        .WillOnce(Return(false));

    EXPECT_FALSE(service->save(sampleLab));
}

TEST_F(LaboratoryServiceTest, ExistsByCodeDelegatesToRepository) {
    EXPECT_CALL(*mockRepo, existsByCode("LAB01"))
        .Times(1)
        .WillOnce(Return(true));

    EXPECT_TRUE(service->existsByCode("LAB01"));
}

TEST_F(LaboratoryServiceTest, FindByCodeReturnsLaboratoryWhenFound) {
    EXPECT_CALL(*mockRepo, findByCode("LAB01"))
        .Times(1)
        .WillOnce(Return(std::optional<ClinicalAnalysisLaboratory>(sampleLab)));

    auto result = service->findByCode("LAB01");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->getCode(), "LAB01");
}

TEST_F(LaboratoryServiceTest, FindByCodeReturnsNulloptWhenNotFound) {
    EXPECT_CALL(*mockRepo, findByCode("LAB99"))
        .Times(1)
        .WillOnce(Return(std::nullopt));

    EXPECT_FALSE(service->findByCode("LAB99").has_value());
}

TEST_F(LaboratoryServiceTest, GetAllReturnsAllLaboratories) {
    EXPECT_CALL(*mockRepo, getAll())
        .Times(1)
        .WillOnce(Return(std::vector<ClinicalAnalysisLaboratory>{sampleLab}));

    auto labs = service->getAll();
    ASSERT_EQ(labs.size(), 1u);
    EXPECT_EQ(labs[0].getCode(), "LAB01");
}
#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include "../../Core/headers/domain/ClinicalAnalysisLaboratory.h"
#include "../../Core/headers/domain/InMemoryLaboratoryRepository.h"
#include "../../Core/headers/domain/InMemoryTestTypeRepository.h"
#include "../../Core/headers/domain/services/LaboratoryService.h"
#include "../../Core/headers/domain/services/TestTypeService.h"
#include "../../Core/headers/controllers/RegisterLaboratoryController.h"

// Domain validation

TEST(ClinicalAnalysisLaboratoryTest, ValidLaboratoryCreation) {
    EXPECT_NO_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Central Lab", "Rua da Alegria 100", "221234567", "501234567"));
}

// AC14-1: Code must consist of exactly 5 alphanumeric characters.
TEST(ClinicalAnalysisLaboratoryTest, InvalidCodeThrowsException) {
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB1", "Porto Central Lab", "Rua da Alegria 100", "221234567", "501234567"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB001", "Porto Central Lab", "Rua da Alegria 100", "221234567", "501234567"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LA-01", "Porto Central Lab", "Rua da Alegria 100", "221234567", "501234567"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("", "Porto Central Lab", "Rua da Alegria 100", "221234567", "501234567"), std::invalid_argument);
}

// AC14-3: Name must be between 1 and 20 characters.
TEST(ClinicalAnalysisLaboratoryTest, InvalidNameThrowsException) {
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "", "Rua da Alegria 100", "221234567", "501234567"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "   ", "Rua da Alegria 100", "221234567", "501234567"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", std::string(21, 'A'), "Rua da Alegria 100", "221234567", "501234567"), std::invalid_argument);
    EXPECT_NO_THROW(ClinicalAnalysisLaboratory("LAB01", std::string(20, 'A'), "Rua da Alegria 100", "221234567", "501234567"));
}

// AC14-4: Address must be between 1 and 30 characters.
TEST(ClinicalAnalysisLaboratoryTest, InvalidAddressThrowsException) {
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", "", "221234567", "501234567"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", "   ", "221234567", "501234567"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", std::string(31, 'A'), "221234567", "501234567"), std::invalid_argument);
    EXPECT_NO_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", std::string(30, 'A'), "221234567", "501234567"));
}

// AC14-5: Phone Number must consist of exactly 9 or 11 numeric digits.
TEST(ClinicalAnalysisLaboratoryTest, InvalidPhoneNumberThrowsException) {
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", "Rua A 1", "22123456", "501234567"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", "Rua A 1", "2212345678", "501234567"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", "Rua A 1", "22123456A", "501234567"), std::invalid_argument);
    EXPECT_NO_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", "Rua A 1", "00441234567", "501234567"));
}

// AC14-6: TIN must consist of 9 or 10 numeric digits.
TEST(ClinicalAnalysisLaboratoryTest, InvalidTinThrowsException) {
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", "Rua A 1", "221234567", "50123456"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", "Rua A 1", "221234567", "50123456789"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", "Rua A 1", "221234567", "50123456A"), std::invalid_argument);
    EXPECT_NO_THROW(ClinicalAnalysisLaboratory("LAB01", "Porto Lab", "Rua A 1", "221234567", "5012345678"));
}

// AC14-1

class LaboratoryRepositoryFixture : public ::testing::Test {
protected:
    std::shared_ptr<InMemoryLaboratoryRepository> repo = std::make_shared<InMemoryLaboratoryRepository>();
    LaboratoryService service{repo};
    Parameter sampleParam{"HB001", "Hemoglobin", "Blood hemoglobin", "g/dL", true, 13.0, 17.0};
    TestType sampleTestType{"1001", "BLD01", "Blood Analysis", {sampleParam}};

    void SetUp() override {
        ASSERT_TRUE(repo->save(ClinicalAnalysisLaboratory("LAB01", "Porto Central Lab", "Rua da Alegria 100",
                                                          "221234567", "501234567", {sampleTestType})));
    }
};

TEST_F(LaboratoryRepositoryFixture, CreatesLaboratoryWithoutStoringIt) {
    ClinicalAnalysisLaboratory lab = service.create("LAB02", "Lisbon Lab", "Av. Liberdade 10",
                                                    "211234567", "509876543", {sampleTestType});
    EXPECT_EQ(lab.getCode(), "LAB02");
    EXPECT_EQ(repo->getAll().size(), 1u);
}

TEST_F(LaboratoryRepositoryFixture, SavesLaboratoryWithUniqueCode) {
    ClinicalAnalysisLaboratory lab("LAB02", "Lisbon Lab", "Av. Liberdade 10",
                                   "211234567", "509876543", {sampleTestType});
    EXPECT_TRUE(repo->save(lab));
    EXPECT_EQ(repo->getAll().size(), 2u);
    EXPECT_TRUE(repo->findByCode("LAB02").has_value());
}

TEST_F(LaboratoryRepositoryFixture, RejectsDuplicateCode) {
    ClinicalAnalysisLaboratory duplicateLab("LAB01", "Duplicate Lab", "Rua B 20",
                                            "211234567", "509876543", {sampleTestType});
    EXPECT_FALSE(repo->save(duplicateLab));
    EXPECT_EQ(repo->getAll().size(), 1u);
}


// Controller US14 (with Services)

class RegisterLaboratoryControllerFixture : public ::testing::Test {
protected:
    std::shared_ptr<InMemoryLaboratoryRepository> labRepo;
    std::shared_ptr<InMemoryTestTypeRepository> ttRepo;
    std::shared_ptr<LaboratoryService> labService;
    std::shared_ptr<TestTypeService> ttService;

    Parameter sampleParam{"HB001", "Hemoglobin", "Blood hemoglobin", "g/dL", true, 13.0, 17.0};
    TestType sampleTestType{"1001", "BLD01", "Blood Analysis", {sampleParam}};

    void SetUp() override {
        labRepo = std::make_shared<InMemoryLaboratoryRepository>();
        ttRepo = std::make_shared<InMemoryTestTypeRepository>();
        labService = std::make_shared<LaboratoryService>(labRepo);
        ttService = std::make_shared<TestTypeService>(ttRepo);
        ttRepo->save(sampleTestType);
    }
};

TEST_F(RegisterLaboratoryControllerFixture, CreatesAndSavesValidLaboratory) {
    RegisterLaboratoryController controller(labService, ttService);

    auto availableTestTypes = controller.getTestTypes();
    ASSERT_EQ(availableTestTypes.size(), 1u);

    ASSERT_TRUE(controller.createLaboratory("LAB01", "Porto Central Lab", "Rua da Alegria 100",
                                            "221234567", "501234567", availableTestTypes));
    EXPECT_TRUE(controller.saveLaboratory());
    ASSERT_EQ(labRepo->getAll().size(), 1u);
    EXPECT_EQ(labRepo->getAll()[0].getSupportedTestTypes().size(), 1u);
}

TEST_F(RegisterLaboratoryControllerFixture, RejectsEmptySupportedTestTypes) {
    RegisterLaboratoryController controller(labService, ttService);

    EXPECT_FALSE(controller.createLaboratory("LAB01", "Porto Central Lab", "Rua da Alegria 100",
                                             "221234567", "501234567", {}));
    EXPECT_FALSE(controller.getLastError().empty());
    EXPECT_FALSE(controller.saveLaboratory());
    EXPECT_TRUE(labRepo->getAll().empty());
}

TEST_F(RegisterLaboratoryControllerFixture, RejectsInvalidDataAndSavesNothing) {
    RegisterLaboratoryController controller(labService, ttService);

    EXPECT_FALSE(controller.createLaboratory("BAD", "Porto Central Lab", "Rua da Alegria 100",
                                             "221234567", "501234567", {sampleTestType}));
    EXPECT_FALSE(controller.getLastError().empty());
    EXPECT_FALSE(controller.saveLaboratory());
    EXPECT_TRUE(labRepo->getAll().empty());
}

TEST_F(RegisterLaboratoryControllerFixture, ReportsDuplicateCodeOnSave) {
    RegisterLaboratoryController first(labService, ttService);
    ASSERT_TRUE(first.createLaboratory("LAB01", "Porto Central Lab", "Rua da Alegria 100",
                                       "221234567", "501234567", {sampleTestType}));
    ASSERT_TRUE(first.saveLaboratory());

    RegisterLaboratoryController second(labService, ttService);
    ASSERT_TRUE(second.createLaboratory("LAB01", "Gaia Lab", "Av. Republica 50",
                                        "229876543", "509876543", {sampleTestType}));
    EXPECT_FALSE(second.saveLaboratory());
    EXPECT_FALSE(second.getLastError().empty());
    EXPECT_EQ(labRepo->getAll().size(), 1u);
}

TEST_F(RegisterLaboratoryControllerFixture, SaveWithoutCreateFails) {
    RegisterLaboratoryController controller(labService, ttService);
    EXPECT_FALSE(controller.saveLaboratory());
}